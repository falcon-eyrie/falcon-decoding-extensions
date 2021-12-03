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

  feature_labels_ = {"hardware ts", "depth","amplitude", "slope"};

  add_option("channelmap", channel_pos_, "Relation between channel number and depth.", false);
  add_option(THRESHOLD, initial_threshold_,
             "Spike detection threshold in data units.");
  add_option(PEAK_LIFETIME, initial_peak_lifetime_,
             "Peak life time in samples");

  add_option("invert_signal", invert_signal_,
             "invert a signal to detect negative spikes");
}

void SpikeFeatures::CreatePorts(){
    data_in_port_ = create_input_port<TimeSeriesType<double>>(
        "waveform", TimeSeriesType<double>::Capabilities(ChannelRange(1, MAX_NCHANNELS)),
        PortInPolicy(SlotRange(1)));


    data_out_port_ = create_output_port<ColumnsType<double>>(
        "data", ColumnsType<double>::Parameters(feature_labels_, 1000), PortOutPolicy(SlotRange(1)));

    threshold_ = create_static_state(THRESHOLD, initial_threshold_(), true,
                                     Permission::WRITE);

    peak_lifetime_ = create_static_state(PEAK_LIFETIME, initial_peak_lifetime_(),
                                         true, Permission::WRITE);
}

void SpikeFeatures::CompleteStreamInfo() {
    nsamples_= data_in_port_->prototype(0).nsamples();
    ncolumns_ = data_in_port_->prototype(0).ncolumns();
}

void SpikeFeatures::Prepare(GlobalContext &context) {
    for(size_t i=0; i< ncolumns_/ngroup_; i++ ){

        if(invert_signal_()){
            spike_detectors_.push_back(
                        std::make_unique<dsp::algorithms::SpikeDetector>(ngroup_, initial_threshold_(),
                                                                         initial_peak_lifetime_(),
                                                                         dsp::algorithms::SpikeDetectionSign::DOWN));
        }else{
            spike_detectors_.push_back(
                        std::make_unique<dsp::algorithms::SpikeDetector>(ngroup_, initial_threshold_(),
                                                                         initial_peak_lifetime_(),
                                                                         dsp::algorithms::SpikeDetectionSign::UP));
        }
    }
}


void SpikeFeatures::Process(ProcessingContext &context) {
    TimeSeriesType<double>::Data *data_in = nullptr;
    ColumnsType<double>::Data *data_out = nullptr;

    while (!context.terminated()) {

        if (!data_in_port_->slot(0)->RetrieveData(data_in) ){
          break;
        }
        // claim output data buckets
        data_out = data_out_port_->slot(0)->ClaimData(false);

        // detect spikes sample by sample and collect each detected spike
        unsigned int spike_number = 0;
        size_t channel_detector = 0;

        for (size_t channel = 0; channel < data_in->ncolumns(); channel=channel+ngroup_) {
            // 1 major limitation - can have only 1 spike in the packet
            // not much a limitation as we keep the epoch as small as possible (10 samples)
            // but still a problem to raise if we could have multiple spikes in the same packet
            spike_detectors_[channel_detector]->set_threshold(threshold_->get());
            spike_detectors_[channel_detector]->set_peak_life_time(peak_lifetime_->get());

            for (size_t sample = 0; sample < data_in->nsamples();++sample) {

                if (spike_detectors_[channel_detector]->is_spike<double *>(
                        data_in->sample_timestamp(sample),
                        data_in->begin_sample(sample)+channel)) {

                //  if(spike_detectors_[d]->detection_mode_ == dsp::algorithms::SpikeDetectionMode::VALLEY){
                      auto amp = spike_detectors_[channel_detector]->amplitudes_detected_spike();
                      auto max_index =std::max_element(amp.begin(), amp.end()) - amp.begin();
                      data_out->set_data_sample(spike_number, "hardware ts", static_cast<double>(spike_detectors_[channel_detector]->timestamp_detected_spike()));
                      data_out->set_data_sample(spike_number, "depth", static_cast<double>(channel+max_index));
                      data_out->set_data_sample(spike_number, "amplitude", amp[max_index]);
                      data_out->set_data_sample(spike_number, "slope",  spike_detectors_[channel_detector]->slopes_detected_spike()[channel+max_index]);


                      LOG(INFO)<< "detected 1 spike: " << amp[max_index]  << " channel: "<< channel+max_index ;

                  /*}
                  else{
                      // TODO
                      //auto amp = spike_detectors_[d]->amplitude_detected_valley();
                      //auto max_index = spike_detectors_[d]->channel_max_peak_;

                      data_out->set_data_sample(spike_number, "distance2peak",
                                                data_in->sample_timestamp(sample)-data_out->data_sample(spike_number,"hardware ts"));

                  }*/

                  spike_number++;
                }
            }
            channel_detector++;
        }

        data_out->set_source_timestamp();
        data_out->set_hardware_timestamp(data_in->hardware_timestamp());

        // publish and release data
        data_out_port_->slot(0)->PublishData();
        data_in_port_->slot(0)->ReleaseData();

    }
}


REGISTERPROCESSOR(SpikeFeatures)
