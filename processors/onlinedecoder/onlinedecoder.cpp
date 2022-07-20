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
    add_option("decoding model path", model_path_, "path of the hdf5 decoding model computed offline.", true);
}
void OnlineDecoder::Configure(const GlobalContext &context){

    auto path = context.resolve_path(model_path_())+"/decoder.hdf5";
    LOG(DEBUG) << "Using decoding model in path: " << path;
    if (not path_exists(path)){
            throw ProcessingConfigureError(". The path for the model does not exists: " + path, name());
    }

    decoder_ = Decoder::load_from_hdf5(path);
}

void OnlineDecoder::CreatePorts(){
    data_in_port_ = create_input_port<ColumnsType<double>>("loglikelihood", ColumnsType<double>::Capabilities({"logL"}),
                                                            PortInPolicy(SlotRange(0, decoder_->nsources())));

    data_out_port_ = create_output_port<ColumnsType<double>>("posterior", ColumnsType<double>::Parameters({"posterior likelihood"},
                                                             decoder_->grid_size()),
                                                             PortOutPolicy());
}

void OnlineDecoder::CompleteStreamInfo() {
    grid_size_ = decoder_->grid_size();
    nslots_ = data_in_port_->number_of_slots();

    data_out_port_->streaminfo(0).set_stream_parameters(data_in_port_->streaminfo(0));

    for (slot_ = 0; slot_ <  nslots_; ++slot_) {
        if(data_in_port_->prototype(slot_).nsamples() != grid_size_){
            throw ProcessingStreamInfoError(". the stimulus grid size does not match between the likelihood size sent in input "
                                            "and the decoder model used by this processor.", name());
        }
    }
}

void OnlineDecoder::Process(ProcessingContext &context){

    ColumnsType<double>::Data* data_in = nullptr;
    ColumnsType<double>::Data *data_out = nullptr;
    uint64_t hardware_ts;

    std::vector<double> logL(grid_size_);


    while (!context.terminated()) {
        std::fill(logL.begin(), logL.end(), 0);
        for (slot_ = 0; slot_ < nslots_; ++slot_) {
            if (!data_in_port_->slot(slot_)->RetrieveData(data_in)) {
                break;
            }

            // Merge all logL sources by summation
            std::transform(logL.begin(), logL.end(), data_in->data().begin(),
                           logL.begin(), std::plus<double>());

            if(slot_==0){
                hardware_ts = data_in->hardware_timestamp();
            }

            data_in_port_->slot(slot_)->ReleaseData();

        }
        decoder_->compute_posterior(logL.data(), 0, normalize_()); //0 because union are not supported in online decoding

        data_out = data_out_port_->slot(0)->ClaimData(false);
        data_out->set_hardware_timestamp(hardware_ts);
        data_out->set_source_timestamp();
        data_out->set_data_column("posterior likelihood", logL);
        data_out_port_->slot(0)->PublishData();

    }

}

REGISTERPROCESSOR(OnlineDecoder)
