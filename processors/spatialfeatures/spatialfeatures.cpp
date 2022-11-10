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

#include "spatialfeatures.hpp"

SpatialFeatures::SpatialFeatures() : IProcessor(){}

void SpatialFeatures::CreatePorts(){

    positions_in_port_ = create_input_port<TrackingType>("position", TrackingType::Capabilities(),
                                                         PortInPolicy(SlotRange(1)));

    spike_in_port_ = create_input_port<ColumnsType<double>>("spike features", ColumnsType<double>::Capabilities(ChannelRange(1, 10), SampleRange(0, 30000)),
                                                            PortInPolicy(SlotRange(0, 400)));

    data_out_port_ = create_output_port<ColumnsType<double>>("spatial features",
                                                             ColumnsType<double>::Parameters({"position"}, 0, true),
                                                             PortOutPolicy(SlotRange(0, 400)));
}

void SpatialFeatures::CompleteStreamInfo() {

    nslots_ = spike_in_port_->number_of_slots();
    std::vector<std::string> features;
    if (spike_in_port_->number_of_slots() != data_out_port_->number_of_slots()) {
        auto err_msg = "Number of output slots (" +
                std::to_string(data_out_port_->number_of_slots()) +
                ") on port '" + data_out_port_->name() +
                "' does not match number of input slots (" +
                std::to_string(spike_in_port_->number_of_slots()) +
                ") on port '" + spike_in_port_->name() + "'.";
        throw ProcessingStreamInfoError(err_msg, name());
    }

    for(slot_=0; slot_<nslots_; slot_++){
        features.clear();
        data_out_port_->streaminfo(slot_).set_stream_parameters(spike_in_port_->streaminfo(slot_));

        features = spike_in_port_->prototype(0).labels();
        features.push_back("position");
        data_out_port_->streaminfo(slot_).set_parameters(ColumnsType<double>::Parameters(features, 0, true));
    }

    bins_ = spike_in_port_->streaminfo(0).stream_rate()/positions_in_port_->streaminfo(0).stream_rate();
}

void SpatialFeatures::Process(ProcessingContext &context){

    ColumnsType<double>::Data* spike_in = nullptr;
    std::vector<TrackingType::Data*> position_in;

    std::queue<ColumnsType<double>::Data*> spikes_received;

    ColumnsType<double>::Data *data_out = nullptr;
    double prev_linearized_position=-1, position_linearized;

    std::vector<double> linearized_interpolated_position;
    std::vector<double> linearized_position;
    std::vector<double> p;

    while (!context.terminated()) {
        if (!positions_in_port_->slot(0)->RetrieveDataAll(position_in, 0)) {
            break;
        }

        for(auto position: position_in){
            position_linearized = position->linearized_position();
            if(prev_linearized_position == -1){
                LOG(DEBUG) << "Received first position - wait the next one for start encoding";
                prev_linearized_position = position_linearized;
                linearized_interpolated_position.clear();
                break;
            }

            linearized_interpolated_position = interpolate(prev_linearized_position, position_linearized, bins_);

            for(auto i = bins_-1; i>=0 ; i--){
                for(auto feat: spikes_received.front()->labels()){
                    data_out->clone_column(feat, *spike_in);
                }
                spikes_received.pop();
                p.clear();
                std::fill_n(p.begin(), spike_in->nsamples(), linearized_interpolated_position[i]);
                data_out->set_data_column("position", p);

                data_out->set_hardware_timestamp(spike_in->hardware_timestamp());
                data_out->set_source_timestamp();
                data_out_port_->slot(slot_)->PublishData();
            }
            prev_linearized_position = position_linearized;
           // spikes_received.empty(); Clear the queue ?
        }

        positions_in_port_->slot(0)->ReleaseData();

        for (slot_ = 0; slot_ < nslots_; ++slot_) {
            if (!spike_in_port_->slot(slot_)->RetrieveData(spike_in, 0)) {
                break;
            }

            spikes_received.push(spike_in);
            data_out = data_out_port_->slot(0)->ClaimData(false);

            spike_in_port_->slot(slot_)->ReleaseData();
        }
    }

}

REGISTERPROCESSOR(SpatialFeatures)
