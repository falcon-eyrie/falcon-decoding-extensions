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

  feature_labels_ = {"hardware ts", "depth","amplitude"};

  add_option("channelmap", channel_pos_, "Relation between channel number and depth.", true);
  add_option(THRESHOLD, initial_threshold_,
             "Spike detection threshold in data units.");
  add_option(PEAK_LIFETIME, initial_peak_lifetime_,
             "Peak life time in samples");

}

void SpikeFeatures::CreatePorts(){
    data_in_port_ = create_input_port<TimeSeriesType<double>>(
        "waveform", TimeSeriesType<double>::Capabilities(ChannelRange(1, MAX_NCHANNELS)),
        PortInPolicy(SlotRange(1)));


    data_out_port_ = create_output_port<ColumnsType<double>>(
        "data", ColumnsType<double>::Capabilities(feature_labels_.size()),
         ColumnsType<double>::Parameters(), PortOutPolicy(SlotRange(1)));

    threshold_ = create_static_state(THRESHOLD, initial_threshold_(), true,
                                     Permission::WRITE);

    peak_lifetime_ = create_static_state(PEAK_LIFETIME, initial_peak_lifetime_(),
                                         true, Permission::WRITE);
}

void SpikeFeatures::CompleteStreamInfo() {
    data_out_port_->streaminfo(0).set_parameters(feature_labels_);
}

void SpikeFeatures::Prepare(GlobalContext &context) {
  spike_detector_.reset(new dsp::algorithms::SpikeDetectorNeuropixels(
      initial_threshold_(), initial_peak_lifetime_()));
}


void SpikeFeatures::Process(ProcessingContext &context) {
    TimeSeriesType<double>::Data *data_in = nullptr;
    ColumnsType<double>::Data *data_out = nullptr;

    while (!context.terminated()) {
        spike_detector_->set_threshold(threshold_->get());
        spike_detector_->set_peak_life_time(peak_lifetime_->get());

        if (!data_in_port_->slot(0)->RetrieveData(data_in) ){
          break;
        }
        // claim output data buckets
        data_out = data_out_port_->slot(0)->ClaimData(false);


        // if invert signal
        // ?? --- Removed because not needed for now

        // detect spikes sample by sample and collect each detected spike
        for (size_t channel = 0; channel < data_in->ncolumns(); ++channel) {
              spike_detector_->find_spikes(channel, data_in->sample_timestamps(), data_in->begin_column_by_index(channel));

        }

        unsigned int i = 0;
        for(unsigned int j=0; j< spike_detector_->nspikes(); j++){
            data_out->set_data_sample(i, "hardware ts", spike_detector_->timestamps_detected_spike()[j]);
            auto channel = data_in->column_labels()[spike_detector_->channels_detected_spike()[j]];
            data_out->set_data_sample(i, "depth", channel_pos_().at(channel));
            data_out->set_data_sample(i, "amplitude", spike_detector_->amplitudes_detected_spike()[j]);
            i++;
        }

        data_out->set_source_timestamp();
        data_out->set_hardware_timestamp(data_in->hardware_timestamp());

        // publish and release data
        data_out_port_->slot(0)->PublishData();
        data_in_port_->slot(0)->ReleaseData();

    }
}


REGISTERPROCESSOR(SpikeFeatures)
