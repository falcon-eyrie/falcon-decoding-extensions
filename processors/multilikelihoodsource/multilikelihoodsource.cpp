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

#include "multilikelihoodsource.hpp"
#include "utilities/string.hpp"

MultiLikelihoodSource::MultiLikelihoodSource(): IProcessor(){
    add_option("decode ripple bin", delta_t_, "other called delta_t");
    add_option("decoding model path", model_path_, "path of the hdf5 decoding model compute offline.", true);
}

void MultiLikelihoodSource::Configure(const GlobalContext &context){
    path_ = context.resolve_path(model_path_());
    if (not path_exists(path_)){
            throw ProcessingConfigureError(". The path for the model does not exists: " + path_, name());
    }
}

void MultiLikelihoodSource::CreatePorts() {

  std::vector<std::string> feature_labels({"hardware ts","depth","amplitude","slope"}); // Don't think the hardware ts should be part of the feature ??

  data_in_port_ = create_input_port<ColumnsType<double>>(
      ColumnsType<double>::Capabilities(feature_labels),
      PortInPolicy(SlotRange(0, MAX_NCHANNELS)));

  data_out_port_ = create_output_port<ColumnsType<double>>(
      "data", ColumnsType<double>::Parameters({"logL"}),
      PortOutPolicy(SlotRange(0, 1)));
}

void MultiLikelihoodSource::CompleteStreamInfo() {

  nslots_ = data_in_port_->number_of_slots();

  for (s_ = 0; s_ < nslots_; ++s_) {
      auto stream_name = data_in_port_->prototype(s_).streamname();
      if (not path_exists(path_ + "/" + stream_name + ".hdf5")){
              throw ProcessingConfigureError(". The path for the model does not exists: " + path_, name());
      }
      likelihoods_[stream_name] = PoissonLikelihood::load_from_hdf5( path_ + "/" + stream_name + ".hdf5");
  }
  grid_size_ = likelihoods_.begin()->second->grid().size();

  data_out_port_->streaminfo(0).set_parameters(ColumnsType<double>::Parameters({"logL"}, grid_size_, data_in_port_->prototype(0).streamname()));
  data_out_port_->streaminfo(0).set_stream_rate(data_in_port_->streaminfo(0).stream_rate());

}

void MultiLikelihoodSource::Process(ProcessingContext &context){
    ColumnsType<double>::Data *data_in = nullptr;
    ColumnsType<double>::Data *data_out = nullptr;

    while (!context.terminated()) {
        double result[grid_size_]; // improve this step once the decoding lib has been refactor to use iterator
        std::fill_n(result, grid_size_, 0);

        for (s_ = 0; s_ < nslots_; ++s_) {

            if (!data_in_port_->slot(s_)->RetrieveData(data_in)) {
              break;
            }
            double event[data_in->ncolumns()*data_in->nsamples()];  // improve this step once the decoding lib has been refactor to use iterator
            std::copy(data_in->data().begin(), data_in->data().end(), event);

            likelihoods_[data_in->streamname()]->logL(event, data_in->nsamples(), delta_t_(), result );

            data_in_port_->slot(s_)->ReleaseData();
        }


        data_out = data_out_port_->slot(0)->ClaimData(false);
        std::vector<double> out(result, result + grid_size_); // improve this step once the decoding lib has been refactor to use iterator
        data_out->set_data_column(0, out);
        data_out_port_->slot(0)->PublishData();
    }
}

REGISTERPROCESSOR(MultiLikelihoodSource)
