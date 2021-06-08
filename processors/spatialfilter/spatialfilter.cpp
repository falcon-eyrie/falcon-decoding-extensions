// ---------------------------------------------------------------------
// This file is part of falcon-core.
//
// Copyright (C) 2015, 2016, 2017 Neuro-Electronics Research Flanders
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

#include "spatialfilter.hpp"

#include <chrono>
#include <exception>
#include <string>

SpatialFilter::SpatialFilter() : IProcessor() {
  add_option("filter weight", weight_def_, "Filter weight definition.", true);
}

void SpatialFilter::Configure(const GlobalContext &context) {

  std::string f = context.resolve_path(
        weight_def_()["file"].as<std::string>(), "filters");

  if(!weights_.load(f)){
    LOG(WARNING) << "problem with loading the weight file";
  }
}

void SpatialFilter::CreatePorts() {
  data_in_port_ = create_input_port<TimeSeriesType<double>>(
      "data", TimeSeriesType<double>::Capabilities(ChannelRange(1, 385)),
      PortInPolicy(SlotRange(0, 385)));

  data_out_port_ = create_output_port<TimeSeriesType<double>>(
      "data", TimeSeriesType<double>::Capabilities(ChannelRange(1, 385)),
      TimeSeriesType<double>::Parameters(), PortOutPolicy(SlotRange(0, 385)));
}

void SpatialFilter::CompleteStreamInfo() {
  // check if we have the same number of input and output slots
  if (data_in_port_->number_of_slots() != data_out_port_->number_of_slots()) {
    auto err_msg = "Number of output slots (" +
                   std::to_string(data_out_port_->number_of_slots()) +
                   ") on port '" + data_out_port_->name() +
                   "' does not match number of input slots (" +
                   std::to_string(data_in_port_->number_of_slots()) +
                   ") on port '" + data_in_port_->name() + "'.";
    throw ProcessingStreamInfoError(err_msg, name());
  }

  for (int k = 0; k < data_in_port_->number_of_slots(); ++k) {
    data_out_port_->streaminfo(k).set_stream_rate(
        data_in_port_->streaminfo(k).stream_rate());
    data_out_port_->streaminfo(k).set_parameters(
        data_in_port_->streaminfo(k).parameters());
  }
}

void SpatialFilter::Process(ProcessingContext &context) {
  TimeSeriesType<double>::Data *data_in = nullptr;
  TimeSeriesType<double>::Data *data_out = nullptr;
  auto nslots = data_in_port_->number_of_slots();


  mat data_mat;
  while (!context.terminated()) {
    // go through all slots
    for (unsigned int k = 0; k < nslots; ++k) {
      // retrieve new data
      if (!data_in_port_->slot(k)->RetrieveData(data_in)) {
        break;
      }
      // claim output data buckets
      data_out = data_out_port_->slot(k)->ClaimData(false);

      // filter incoming data
      data_mat= conv_to<mat>::from(data_in->data());
      data_mat.reshape(data_in->ncolumns(), data_in->nsamples());

      data_mat = weights_*data_mat;

      for (unsigned int sample=0; sample<data_in->nsamples(); sample++) {
          auto out = conv_to<std::vector<double>>::from(data_mat.col(sample));

          data_out->set_data_sample(sample, out);
      }
      data_mat.reset();
      data_out->set_sample_timestamps(data_in->sample_timestamps());
      data_out->CloneTimestamps(*data_in);

      // publish and release data
      data_out_port_->slot(k)->PublishData();
      data_in_port_->slot(k)->ReleaseData();
    }
  }

}

REGISTERPROCESSOR(SpatialFilter)
