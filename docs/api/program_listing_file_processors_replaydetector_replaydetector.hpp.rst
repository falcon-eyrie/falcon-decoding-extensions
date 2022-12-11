
.. _program_listing_file_processors_replaydetector_replaydetector.hpp:

Program Listing for File replaydetector.hpp
===========================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_replaydetector_replaydetector.hpp>` (``processors/replaydetector/replaydetector.hpp``)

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
   
   #pragma once
   
   #include "iprocessor.hpp"
   #include "columnsdata/columnsdata.hpp"
   #include "eventdata/eventdata.hpp"
   #include "compressed_decoder_custom/compressed_decoder_custom.hpp"
   
   
   class ReplayDetector : public IProcessor {
     // CONSTRUCTOR and OVERLOADED METHODS
    public:
     ReplayDetector();
     void CreatePorts() override;
     void Process(ProcessingContext &context) override;
   
   
     // DATA PORTS
    protected:
     PortIn<ColumnsType<double>> *data_in_port_;
     PortOut<EventType> *data_out_port_;
     PortIn<EventType> *event_in_port_;
   
    // STATES
   protected:
     StaticState<unsigned long> *history_size_;
   
   private:
    options::Value<unsigned long, true> initial_history_{3};
    options::Double min_peakiness_{0.2};
    options::Double min_peakiness_avg_{0.65};
    options::Double max_2nd_derivative_{6.5};
    options::Int update_interval_{10};
    options::Value<unsigned long, true>  half_integration_window_{4};
    options::Bool spiking_activity_{false};
   
   };
