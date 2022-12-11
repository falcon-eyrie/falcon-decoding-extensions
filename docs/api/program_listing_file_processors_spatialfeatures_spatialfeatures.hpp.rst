
.. _program_listing_file_processors_spatialfeatures_spatialfeatures.hpp:

Program Listing for File spatialfeatures.hpp
============================================

|exhale_lsh| :ref:`Return to documentation for file <file_processors_spatialfeatures_spatialfeatures.hpp>` (``processors/spatialfeatures/spatialfeatures.hpp``)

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
   
   class SpatialFeatures : public IProcessor{
       // CONSTRUCTOR and OVERLOADED METHODS
      public:
       SpatialFeatures();
   
       void CreatePorts() override;
       void CompleteStreamInfo() override;
       void Process(ProcessingContext &context) override;
   
       // VARIABLES
      protected:
       unsigned int slot_;
       SlotType nslots_;
       const int MAX_NCHANNELS=385;
   
   
       // DATA PORTS
      protected:
       PortIn<ColumnsType<double>> *spike_in_port_;
       PortIn<ColumnsType<double>> *spatial_in_port_;
       PortOut<ColumnsType<double>> *data_out_port_;
       options::Value<std::vector<std::string>, false> spatial_features_{};
   
   };
