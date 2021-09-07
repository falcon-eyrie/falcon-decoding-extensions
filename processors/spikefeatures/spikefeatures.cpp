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


#include "spikefeatures.hpp"

SpikeFeatures::SpikeFeatures() : IProcessor(){
  add_option("channelmap", channelmap_def_, "Relation between channel number and depth.", true);
}

void SpikeFeatures::Configure(const GlobalContext &context) {

  std::string f = context.resolve_path(

        channelmap_def_()["file"].as<std::string>(), "filters");

  //Load file in depths_
  channels_pos_ = new std::vector<std::tuple<float, float>>(MAX_NCHANNELS);
}

void SpikeFeatures::CreatePorts(){
    data_in_port_ = create_input_port<MultiChannelType<double>>(
        "waveform", MultiChannelType<double>::Capabilities(ChannelRange(1, MAX_NCHANNELS)),
        PortInPolicy(SlotRange(1)));

    data_spike_port_ = create_input_port<SpikeType>(
        "spikes", SpikeType::Capabilities(),
        PortInPolicy(SlotRange(1)));

    std::vector<std::string> feature_labels({"hardware ts", "depthx", "depthy", "amplitude", "angle", "width"});
    data_out_port_ = create_output_port<FeaturesType<double>>(
        "data", FeaturesType<double>::Capabilities(feature_labels.size()),
         FeaturesType<double>::Parameters(feature_labels), PortOutPolicy(SlotRange(1)));
}

void SpikeFeatures::Process(ProcessingContext &context) {
    MultiChannelType<double>::Data *data_waveform = nullptr;
    SpikeType::Data *data_spikes = nullptr;

    FeaturesType<double>::Data *data_out = nullptr;

    while (!context.terminated()) {
        if (!data_in_port_->slot(0)->RetrieveData(data_waveform) or !data_spike_port_->slot(0)->RetrieveData(data_spikes)) { // data should be both present
          break;
        }

        // check if data are coherent

        if(data_waveform->nchannels() != data_spikes->n_detected_spikes()){
            throw ProcessingError("Received different numbers of waveform and spike detected.", name());
        }

        // claim output data buckets
        data_out = data_out_port_->slot(0)->ClaimData(false);
        auto spike_ts =  data_waveform->sample_timestamps();
        for(unsigned int i=0; i<data_waveform->nchannels(); i++){

          data_out->set_data_sample(i, "hardware ts", data_spikes->ts_detected_spikes(i));
          data_out->set_data_sample(i, "depthx", 0/* channels_pos_[data_in->channel_detected_spikes(i)][0]*/);
          data_out->set_data_sample(i, "depthy", 0 /*channels_pos_[data_in->channel_detected_spikes(i)][1]*/);
          data_out->set_data_sample(i, "amplitude", *(data_spikes->spike_amplitudes(i)));


          auto waveform = data_waveform->begin_channel(i);
          // compute angle spike
          // computer width spike
          data_out->set_data_sample(i, "angle", 0 /*TODO*/);
          data_out->set_data_sample(i, "width", 0 /*TODO*/);

        }

        // publish and release data
        data_out_port_->slot(0)->PublishData();
        data_in_port_->slot(0)->ReleaseData();
        data_spike_port_->slot(0)->ReleaseData();

    }
}


REGISTERPROCESSOR(SpikeFeatures)
