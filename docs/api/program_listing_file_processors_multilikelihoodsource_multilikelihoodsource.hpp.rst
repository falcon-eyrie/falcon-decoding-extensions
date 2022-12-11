
.. _program_listing_file_processors_multilikelihoodsource_multilikelihoodsource.hpp:

Program Listing for File multilikelihoodsource.hpp
==================================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_multilikelihoodsource_multilikelihoodsource.hpp>` (``processors/multilikelihoodsource/multilikelihoodsource.hpp``)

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
   
   class MultiLikelihoodSource : public IProcessor{
       // CONSTRUCTOR and OVERLOADED METHODS
      public:
       MultiLikelihoodSource();
       void CreatePorts() override;
       void CompleteStreamInfo() override;
       void Prepare(GlobalContext &context) override;
       void Process(ProcessingContext &context) override;
   
       // VARIABLES
      protected:
      FollowerState<std::map<std::string, std::shared_ptr<PoissonLikelihood>>*> *shared_likelihoods_ ;
      unsigned int grid_size_;
      unsigned int slot_;
      SlotType nslots_;
      FollowerState<bool> *to_decode_;
       // DATA PORTS
      protected:
       PortIn<ColumnsType<double>> *data_in_port_;
       PortOut<ColumnsType<double>> *data_out_port_;
   
       // OPTIONS
      protected:
       options::Measurement<double, false> delta_t_{
           0.02, "second", options::positive<double>()};
   
      // CONSTANT
      protected:
       const int MAX_NCHANNELS=400;
   
   };
