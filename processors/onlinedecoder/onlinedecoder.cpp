// ---------------------------------------------------------------------
// This file is part of falcon-core.
//
// Copyright (C) 2021-now Neuro-Electronics Research Flanders
//
// Falcon-server is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// Falcon-server is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with falcon-core. If not, see <http://www.gnu.org/licenses/>.
// ---------------------------------------------------------------------

#include "onlinedecoder.hpp"

OnlineDecoder::OnlineDecoder() : IProcessor(){
    add_option("normalize", normalize_, "enable likelihood normalization");
    add_option("decoding model/path", model_path_, "path of the hdf5 decoding model compute offline.", true);
    add_option("decoding model/name", model_name_, "name of the hdf5 decoding model compute offline.", true);

}
void OnlineDecoder::Configure(const GlobalContext &context){

    auto full_model_path = context.resolve_path(model_path_());
    LOG(INFO) << "Construct model in path: " << full_model_path;
    std::string full_path = full_model_path+ "/" + model_name_();
    if (not path_exists(full_path)){
            throw ProcessingConfigureError(". The path for the model does not exists: " + full_path, name());
    }

    decoder_ = Decoder::load_from_hdf5(model_name_(),full_model_path);
}

void OnlineDecoder::CreatePorts(){
    data_in_port_ = create_input_port<ColumnsType<double>>("data", ColumnsType<double>::Capabilities({"logL"}),
                                                            PortInPolicy(SlotRange(0, decoder_->nsources())));

    data_out_port_ = create_output_port<ColumnsType<double>>("data", ColumnsType<double>::Parameters({"posterior likelihood"},
                                                                                                        decoder_->grid_size()),

                                                             PortOutPolicy());

    //shared_decoder_ = create_readable_shared_object(
    //            "decoder", *decoder.get(), Permission::READ);
}

void OnlineDecoder::CompleteStreamInfo() {
    //grid_size_ = shared_decoder_->get().grid_size();
    grid_size_ = decoder_->grid_size();

    data_out_port_->streaminfo(0).set_stream_rate(
                data_in_port_->streaminfo(0).stream_rate());

    for (int index = 0; index <  data_in_port_->number_of_slots(); ++index) {
        if(data_in_port_->prototype(index).nsamples() != grid_size_){
            throw ProcessingStreamInfoError(". the stimulus grid size does not match between the likelihood sent in input "
                                            "and the decoder model used by this processor.", name());
        }
    }
}

void OnlineDecoder::Process(ProcessingContext &context){
    auto nslots = data_in_port_->number_of_slots();
    int index = 0;
    ColumnsType<double>::Data* data_in = nullptr;
    ColumnsType<double>::Data *data_out = nullptr;

    double logL[grid_size_];
    std::fill_n(logL, grid_size_, 0);

    while (!context.terminated()) {

        // Log in a vector all logL for each sources

        for (index = 0; index < nslots; ++index) {
            if (!data_in_port_->slot(index)->RetrieveData(data_in)) {
                break;
            }

            // Merge all logL sources by summation
            std::transform(logL, logL+grid_size_, data_in->data().begin(),
                           data_in->data().begin(), std::plus<double>());

            data_in_port_->slot(index)->ReleaseData();
        }

        //shared_decoder_->get().compute_posterior(logL, 0, normalize_()); //0 because union are not supported in online decodig
        decoder_->compute_posterior(logL, 0, normalize_());

        data_out = data_out_port_->slot(0)->ClaimData(false);
        data_out->CloneTimestamps(*data_in);

        std::vector<double> out(logL, logL + grid_size_);
        data_out->set_data_column("posterior likelihood", out);
        // publish and release data
        data_out_port_->slot(0)->PublishData();
    }

}

REGISTERPROCESSOR(OnlineDecoder)
