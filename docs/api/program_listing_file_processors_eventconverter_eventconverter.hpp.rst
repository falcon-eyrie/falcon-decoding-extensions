
.. _program_listing_file_processors_eventconverter_eventconverter.hpp:

Program Listing for File eventconverter.hpp
===========================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_eventconverter_eventconverter.hpp>` (``processors/eventconverter/eventconverter.hpp``)

.. |exhale_lsh| unicode:: U+021B0 .. UPWARDS ARROW WITH TIP LEFTWARDS

.. code-block:: cpp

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
   
   #pragma once
   
   #include <string>
   
   #include "eventdata/eventdata.hpp"
   #include "iprocessor.hpp"
   
   class EventConverter : public IProcessor {
     // CONSTRUCTOR and OVERLOADED METHODS
   public:
     EventConverter();
     void CreatePorts() override;
     void Process(ProcessingContext &context) override;
     void Postprocess(ProcessingContext &context) override;
   
     // DATA PORTS
   protected:
     PortIn<EventType> *data_in_port_;
     PortOut<EventType> *data_out_port_;
   
     // OPTIONS
   protected:
     options::String event_name_{"stimulation", options::notempty<std::string>()};
     options::Bool replace_{true};
   };
