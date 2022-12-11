
.. _program_listing_file_processors_onlinedecoder_onlinedecoder.hpp:

Program Listing for File onlinedecoder.hpp
==========================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_onlinedecoder_onlinedecoder.hpp>` (``processors/onlinedecoder/onlinedecoder.hpp``)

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
   #include "compressed_decoder_custom/compressed_decoder_custom.hpp"
   
   
   class OnlineDecoder : public IProcessor{
   
   
       // CONSTRUCTOR and OVERLOADED METHODS
      public:
       OnlineDecoder();
       void CreatePorts() override;
       void CompleteStreamInfo() override;
       void Process(ProcessingContext &context) override;
   
       // VARIABLES
      protected:
       FollowerState<std::shared_ptr<Decoder>*> *shared_decoder_ ;
       FollowerState<bool> *to_decode_;
       unsigned int slot_;
       SlotType nslots_;
       const int MAX_NCHANNELS = 385;
       size_t buffer_packet_size_;
       std::vector<std::vector<double>> events_;
       // DATA PORTS
      protected:
       PortIn<ColumnsType<double>> *data_in_port_;
       PortOut<ColumnsType<double>> *data_out_port_; //2d map posterior values
       // OPTIONS
      protected:
       options::Bool normalize_{true};
       options::Measurement<double, false> delta_t_{
           0.02, "second", options::positive<double>()};
   };
