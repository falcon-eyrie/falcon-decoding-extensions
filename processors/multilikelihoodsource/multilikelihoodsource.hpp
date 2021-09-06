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
#include "timeseriesdata/timeseriesdata.hpp"
#include "compressed_decoder_custom/compressed_decoder_custom.hpp"
#include "recording_utilities/channellist.hpp"

class MultiLikelihoodSource : public IProcessor{
    // CONSTRUCTOR and OVERLOADED METHODS
   public:
    MultiLikelihoodSource();
    void CreatePorts() override;
    void Configure(const GlobalContext &context) override;
    void CompleteStreamInfo() override;
    void Process(ProcessingContext &context) override;


    // VARIABLES
   protected:
   std::map<std::string, std::shared_ptr<PoissonLikelihood>> likelihoods_;
   int grid_size_;
   const int MAX_NCHANNELS=383;
   std::string path_;

    // DATA PORTS
   protected:
    PortIn<ColumnsType<double>> *data_in_port_;
    PortOut<ColumnsType<double>> *data_out_port_;

    //FollowerState<std::shared_ptr<Decoder> > *shared_decoder_;
    std::shared_ptr<Decoder> decoder_; // ideally should be remove in favor of the shared_decoder_

    // OPTIONS
   protected:
    options::Double delta_t_{20};
    options::Value<ChannelMap, false> channelmap_;
    options::String model_path_{};
    options::String model_name_{};

};
