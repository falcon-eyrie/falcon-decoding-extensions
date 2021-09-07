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
#include "featuresdata/featuresdata.hpp"
#include "multichanneldata/multichanneldata.hpp"
#include "spikedata/spikedata.hpp"

class SpikeFeatures : public IProcessor {
  // CONSTRUCTOR and OVERLOADED METHODS
 public:
  SpikeFeatures();
  void Configure(const GlobalContext &context);
  void CreatePorts() override;
  void Process(ProcessingContext &context) override;


  // DATA PORTS
 protected:
  PortIn<MultiChannelType<double>> *data_in_port_;
  PortIn<SpikeType> *data_spike_port_;
  PortOut<FeaturesType<double>> *data_out_port_;
  const uint32_t MAX_NCHANNELS=384;


protected:
 options::Value<YAML::Node, false> channelmap_def_{};


private:
 std::vector<std::tuple<float, float>>* channels_pos_;

};
