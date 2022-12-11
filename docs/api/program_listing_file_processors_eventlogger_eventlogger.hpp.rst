
.. _program_listing_file_processors_eventlogger_eventlogger.hpp:

Program Listing for File eventlogger.hpp
========================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_eventlogger_eventlogger.hpp>` (``processors/eventlogger/eventlogger.hpp``)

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
   
   #include "eventdata/eventdata.hpp"
   #include "iprocessor.hpp"
   #include "options/options.hpp"
   #include "options/units.hpp"
   #include "utilities/general.hpp"
   
   class EventLogger : public IProcessor {
     // CONSTRUCTOR and OVERLOADED METHODS
    public:
     EventLogger();
     void CreatePorts() override;
     void Process(ProcessingContext &context) override;
     void Postprocess(ProcessingContext &context) override;
   
     // DATA PORTS
    protected:
     PortIn<EventType> *event_port_;
     EventCounter event_counter_;
   
     // OPTIONS
    protected:
     options::Value<EventType::Data, false> target_event_{
         DEFAULT_EVENT, options::notempty<EventType::Data>()};
   };
