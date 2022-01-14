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

    //add_option("channelmap", channel_pos_, "Relation between channel number and depth.", false);

    add_option(THRESHOLD, initial_threshold_,
               "Spike detection threshold in data units.");
    add_option(PEAK_LIFETIME, initial_peak_lifetime_,
               "Peak life time in samples");

    add_option("invert_signal", invert_signal_,
               "invert a signal to detect negative spikes");

}

void SpikeFeatures::CreatePorts(){
    data_in_port_ = create_input_port<TimeSeriesType<double>>(
                    TimeSeriesType<double>::Capabilities(ChannelRange(1, MAX_NCHANNELS)),
                    PortInPolicy(SlotRange(1, MAX_NCHANNELS)));


    data_out_port_ = create_output_port<ColumnsType<double>>(
                     ColumnsType<double>::Parameters(feature_labels_, 1000),
                     PortOutPolicy(SlotRange(1, MAX_NCHANNELS)));

    threshold_ = create_static_state(THRESHOLD, initial_threshold_(), true,
                                     Permission::WRITE);

    peak_lifetime_ = create_static_state(PEAK_LIFETIME, initial_peak_lifetime_(),
                                         true, Permission::WRITE);
}

void SpikeFeatures::CompleteStreamInfo() {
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
                    ColumnsType<double>::Parameters(feature_labels_, 1000, data_in_port_->prototype(k).streamname()));
    }

}

void SpikeFeatures::Prepare(GlobalContext &context) {
    // Create an independent spike detector by data stream input
    for (int k = 0; k < data_in_port_->number_of_slots(); ++k) {

        if(invert_signal_()){
            spike_detectors_.push_back(
                        std::make_unique<dsp::algorithms::SpikeDetector>(data_in_port_->prototype(k).ncolumns(), initial_threshold_(),
                                                                         initial_peak_lifetime_(),
                                                                         dsp::algorithms::SpikeDetectionSign::DOWN));
        }else{
            spike_detectors_.push_back(
                        std::make_unique<dsp::algorithms::SpikeDetector>(data_in_port_->prototype(k).ncolumns(), initial_threshold_(),
                                                                         initial_peak_lifetime_(),
                                                                         dsp::algorithms::SpikeDetectionSign::UP));
        }
    }
}


void SpikeFeatures::Process(ProcessingContext &context) {
    TimeSeriesType<double>::Data *data_in = nullptr;
    ColumnsType<double>::Data *data_out = nullptr;

    while (!context.terminated()) {
        for (int k = 0; k < data_in_port_->number_of_slots(); ++k) {
            if (!data_in_port_->slot(k)->RetrieveData(data_in) ){
                break;
            }
            // claim output data buckets
            data_out = data_out_port_->slot(k)->ClaimData(false);
            spike_detectors_[k]->set_threshold(threshold_->get());
            spike_detectors_[k]->set_peak_life_time(peak_lifetime_->get());

            unsigned int spike_number = 0;
            for (size_t sample = 0; sample < data_in->nsamples();++sample) {

                if (spike_detectors_[k]->is_spike<double *>(
                            data_in->sample_timestamp(sample),
                            data_in->begin_sample(sample))) {

                    auto amp = spike_detectors_[k]->amplitudes_detected_spike();
                    auto max_index =std::max_element(amp.begin(), amp.end()) - amp.begin();
                    std::string channel_label = data_in->labels()[static_cast<double>(max_index)];
                    data_out->set_data_sample(spike_number, "hardware ts", static_cast<double>(spike_detectors_[k]->timestamp_detected_spike()));
                    data_out->set_data_sample(spike_number, "depth", std::stod(channel_label));  // transform the channel label from string to double
                    data_out->set_data_sample(spike_number, "amplitude", amp[max_index]);
                    data_out->set_data_sample(spike_number, "slope",  spike_detectors_[k]->slopes_detected_spike()[max_index]);


                    LOG(INFO)<< "detected 1 spike: " << amp[max_index]  << " channel: "<< channel_label ;
                    spike_number++;
                }
            }

            data_out->set_source_timestamp();
            data_out->set_hardware_timestamp(data_in->hardware_timestamp());

            // publish and release data
            data_out_port_->slot(k)->PublishData();
            data_in_port_->slot(k)->ReleaseData();
        }
    }
}


REGISTERPROCESSOR(SpikeFeatures)
