
.. _program_listing_file_processors_replaydetector_replaydetector.cpp:

Program Listing for File replaydetector.cpp
===========================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_replaydetector_replaydetector.cpp>` (``processors/replaydetector/replaydetector.cpp``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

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
   
   double compute_slope(const std::vector<double>& data)
   {
       double xSum = 0, ySum = 0, xxSum = 0, xySum = 0, slope;
   
       for (double i = 0.0; i < data.size(); i++)
       {
           xSum += i;
           xxSum += i*i;
           xySum += i * data[i];
           ySum += data[i];
       }
       slope = (data.size() * xySum - xSum * ySum) / (data.size() * xxSum - xSum * xSum);
       return slope;
   }
   
   ReplayDetector::ReplayDetector() : IProcessor(){
   
       add_option("history size", initial_history_,
                  "Initial number of history points .");
       add_option("min peakiness", min_peakiness_,"");
       add_option("min peakiness avg", min_peakiness_avg_,"");
       add_option("max 2nd derivative", max_2nd_derivative_,"");
       add_option("update interval", update_interval_,"");
       add_option("half integration window", half_integration_window_,"");
       add_option("spiking activity sync", spiking_activity_,
                  "deliver replay event when synchronize with another spiking activity (ripple, burst...)");
   }
   
   
   void ReplayDetector::CreatePorts(){
       data_in_port_ = create_input_port<ColumnsType<double>>("posterior", ColumnsType<double>::Capabilities(ChannelRange(1), SampleRange(0, 30000)),
                                                                 PortInPolicy(SlotRange(1)));
   
       if(spiking_activity_()){
           event_in_port_ = create_input_port<EventType>("spiking activity", EventType::Capabilities(),
                                                        PortInPolicy(SlotRange(1)));
       }
   
       data_out_port_ = create_output_port<EventType>(
                   EventType::Parameters("Replay"),
                   PortOutPolicy(SlotRange(1)));
   
   
       history_size_= create_static_state("history size", initial_history_(), true, Permission::WRITE);
   
   
   }
   
   
   
   void ReplayDetector::Process(ProcessingContext &context) {
       ColumnsType<double>::Data *data_in = nullptr;
       EventType::Data *data_out = nullptr;
       EventType::Data *spiking_event_in = nullptr;
       ColumnsType<double>::Data::column_iterator iter_max;
       unsigned long peak_grid_index;
       double peakiness;
       unsigned long  win_half1, win_half2;
       double peakiness_history_avg, prev_slope, slope=0;
       bool posterior_criteria_met;
       int spiking_event_received;
   
       std::vector<double> peakiness_history;
       std::vector<double> peak_history;
   
       while (!context.terminated()) {
           peakiness = 0;
   
           if (!data_in_port_->slot(0)->RetrieveData(data_in) ){
               break;
           }
           if(spiking_activity_()){
               if (!event_in_port_->slot(0)->RetrieveData(spiking_event_in, 0) ){
                   break;
               }
   
               spiking_event_received = event_in_port_->slot(0)->status_read();
           }
   
           iter_max = std::max_element(data_in->begin_column("posterior likelihood"), data_in->end_column("posterior likelihood"));
           peak_grid_index = std::distance(data_in->begin_column("posterior likelihood"), iter_max);
   
           // compute peakiness
   
           win_half1 = std::min(half_integration_window_(), peak_grid_index);
           win_half2 = std::min(half_integration_window_(), data_in->nsamples() - peak_grid_index - 1);
   
           peakiness= std::accumulate(iter_max - win_half1,
                                      iter_max + win_half2, 0.0)/data_in->sum_column("posterior likelihood");
   
           data_in_port_->slot(0)->ReleaseData();
   
           // compute peakiness average across history
           peakiness_history.push_back(peakiness);
           peak_history.push_back(peak_grid_index);
           // compute slope differences (2nd derivative)
           // compute linear regression on the history
           // save the slope
           prev_slope = slope;
           slope = compute_slope(peak_history);
   
           // do the diff with the previous slope
   
           if(peakiness_history.size() >= history_size_->get()){
   
               peakiness_history_avg = std::accumulate(peakiness_history.end()-history_size_->get(),
                                                       peakiness_history.end(), 0)/ history_size_->get();
   
               if(peakiness_history.size() == history_size_->get()){
                   LOG(INFO)<< name() << "Enough history has been agregated. Peakiness average is " << peakiness_history_avg;
               }
   
               posterior_criteria_met = peakiness > min_peakiness_() &&
                       peakiness_history_avg > min_peakiness_avg_() &&
                       std::abs(slope-prev_slope) < max_2nd_derivative_()
                       && (!spiking_activity_() or spiking_event_received > 0);
   
               if(posterior_criteria_met){
                   data_out = data_out_port_->slot(0)->ClaimData(false);
   
                   data_out->set_source_timestamp();
                   data_out->set_hardware_timestamp(data_in->hardware_timestamp());
                   data_out->set_event("replay");
                   data_out_port_->slot(0)->PublishData();
               }
   
           }
       }
   }
   
   
   
   
   REGISTERPROCESSOR(ReplayDetector)
