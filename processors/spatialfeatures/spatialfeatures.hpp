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
#include "trackingdata/trackingdata.hpp"

std::vector<double> interpolate(float pos1, float pos2, int bins){
    float dx = abs(pos2-pos1)/bins;

    std::vector<double> output(bins);

    for(int i=0; i<bins; i++){
        output[i] = pos1 + dx*i;
    }
    return output;
}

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
    double bins_;

    // DATA PORTS
   protected:
    PortIn<ColumnsType<double>> *spike_in_port_;
    PortIn<TrackingType> *positions_in_port_;
    PortOut<ColumnsType<double>> *data_out_port_;

};
