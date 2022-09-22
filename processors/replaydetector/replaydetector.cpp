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


#include "replaydetector.hpp"

ReplayDetector::ReplayDetector() : IProcessor(){

    add_option("history size", initial_history_,
               "Initial number of history points .");
    add_option("min peakiness", min_peakiness_,"");
    add_option("min peakiness avg", min_peakiness_avg_,"");
    add_option("max 2nd derivative", max_2nd_derivative_,"");
    add_option("update interval", update_interval_,"");
    add_option("decoding model path", model_path_,
               "path of the hdf5 decoding model computed offline.", true);
}
void ReplayDetector::Configure(const GlobalContext &context){
    std::string path = context.resolve_path(model_path_());
    if (not path_exists(path)){
            throw ProcessingConfigureError("The path for the model does not exists: " + path, name());
    }
    decoder_ = Decoder::load_from_hdf5( path + "/decoder.hdf5");

}

void ReplayDetector::CreatePorts(){
    data_in_port_ = create_input_port<ColumnsType<double>>(
                    ColumnsType<double>::Capabilities(ChannelRange(1)),
                    PortInPolicy(SlotRange(1)));


    data_out_port_ = create_output_port<EventType>(
                     EventType::Parameters("Replay"),
                     PortOutPolicy(SlotRange(1)));


    history_= create_static_state("history size", initial_history_(), true,
                                       Permission::WRITE);

}



void ReplayDetector::Process(ProcessingContext &context) {
    ColumnsType<double>::Data *data_in = nullptr;
    EventType::Data *data_out = nullptr;
    std::vector<double>::iterator iter_max;
    int max;
    while (!context.terminated()) {
        for (int s_ = 0; s_ < data_in_port_->number_of_slots(); ++s_) {

            if (!data_in_port_->slot(s_)->RetrieveData(data_in) ){
                break;
            }

            // compute peakiness
            // compute peakiness average across history
            // compute slope differences (2nd derivative)

            iter_max = std::max_element(data_in->data().begin(), data_in->data().end());
            max = std::distance(data_in->data().begin(), iter_max);
            bool posterior_criteria_met = peakiness > min_peakiness_() &&
                                          peakiness_history_avg > min_peakiness_avg_() &&
                                          std::abs(slope_differences()).min() < max_2nd_derivative_()
            // claim output data buckets
            if(posterior_criteria_met){
               data_out = data_out_port_->slot(s_)->ClaimData(false);

               data_out->set_source_timestamp();
               data_out->set_hardware_timestamp(data_in->hardware_timestamp());
               data_out->set_event("replay");
               data_out_port_->slot(s_)->PublishData();
            }

            data_in_port_->slot(s_)->ReleaseData();
        }
    }
}


REGISTERPROCESSOR(ReplayDetector)
