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
    add_option("channelmap", channelmap_, "Mapping of columns in different datastreams.", true);
    add_option("decoding model/path", model_path_, "path of the hdf5 decoding model compute offline.", true); // ideally should be remove to use shared object
    add_option("decoding model/name", model_name_, "name of the hdf5 decoding model compute offline.", true); // ideally should be remove to use shared object
}

void MultiLikelihoodSource::Configure(const GlobalContext &context){
    path_ = context.resolve_path(model_path_());
    LOG(INFO) << "Construct model in path: " << path_;
    if (not path_exists(path_)){
            throw ProcessingConfigureError(". The path for the model does not exists: " + path_, name());
    }
}

void MultiLikelihoodSource::CreatePorts() {

  std::vector<std::string> feature_labels({"hardware ts", "depth","amplitude", "slope"});
  data_in_port_ = create_input_port<ColumnsType<double>>(
      "features",
      ColumnsType<double>::Capabilities(feature_labels),
      PortInPolicy(SlotRange(0, MAX_NCHANNELS)));

  data_out_port_ = create_output_port<ColumnsType<double>>(
      "Logl", ColumnsType<double>::Parameters({"Logl"}),
      PortOutPolicy(SlotRange(1)));
}

void MultiLikelihoodSource::CompleteStreamInfo() {
  data_out_port_->streaminfo(0).set_parameters(
            ColumnsType<double>::Parameters({"Logl"}, grid_size_));  // 1 columns {"Logl"}, and N samples = N linearized position bins (set in the trained model)
  data_out_port_->streaminfo(0).set_stream_rate(data_in_port_->streaminfo(0).stream_rate());

  for (unsigned int s = 0; s < data_in_port_->number_of_slots(); ++s) {
      auto stream_name = data_in_port_->prototype(s).streamname() + ".hdf5";
      likelihoods_[stream_name] = PoissonLikelihood::load_from_hdf5(stream_name, path_);
  }
  grid_size_ = likelihoods_.begin()->second->ndim_stimulus();
}

void MultiLikelihoodSource::Process(ProcessingContext &context){
    ColumnsType<double>::Data *data_in = nullptr;
    ColumnsType<double>::Data *data_out = nullptr;

    while (!context.terminated()) {
        double result[grid_size_];
        std::fill_n(result, grid_size_, 0);

        for (unsigned int s = 0; s < data_in_port_->number_of_slots(); ++s) {

            if (!data_in_port_->slot(0)->RetrieveData(data_in)) {
              break;
            }

            data_out = data_out_port_->slot(0)->ClaimData(false);
            double event[data_out->ncolumns()*data_out->nsamples()];
            std::copy(data_out->data().begin(), data_out->data().end(), event);
            likelihoods_[data_in->streamname()]->logL(event, data_in->nsamples(), delta_t_(), result );
        }

        std::vector<double> out(result, result + grid_size_);
         // Output needed = logL being the addition of logL from each sources
        data_out->set_data_column(0, out);
        data_out_port_->slot(0)->PublishData();
    }
}

REGISTERPROCESSOR(MultiLikelihoodSource)
