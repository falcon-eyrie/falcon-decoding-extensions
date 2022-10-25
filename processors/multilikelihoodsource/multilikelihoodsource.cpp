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

#include "multilikelihoodsource.hpp"
#include "utilities/string.hpp"

MultiLikelihoodSource::MultiLikelihoodSource(): IProcessor(){
    add_option("decoding size", delta_t_, "Time bin size for decoding (aka delta_t).");
    add_option("decoding model path", model_path_, "path of the hdf5 decoding model computed offline.", true);
}

void MultiLikelihoodSource::Configure(const GlobalContext &context){
    path_ = context.resolve_path(model_path_());
    if (not path_exists(path_)){
            throw ProcessingConfigureError("The path for the model does not exists: " + path_, name());
    }
}

void MultiLikelihoodSource::CreatePorts() {

  data_in_port_ = create_input_port<ColumnsType<double>>(
      ColumnsType<double>::Capabilities(ChannelRange(1, MAX_NCHANNELS), SampleRange(0, MAX_NCHANNELS)),
      PortInPolicy(SlotRange(0, MAX_NCHANNELS)));

  data_out_port_ = create_output_port<ColumnsType<double>>(
      "loglikelihood", ColumnsType<double>::Parameters({"logL"}),
      PortOutPolicy(SlotRange(0, 1)));


  to_decode_ = create_follower_state("to decode", true, Permission::READ);
}

void MultiLikelihoodSource::CompleteStreamInfo() {

  nslots_ = data_in_port_->number_of_slots();
  std::string stream_name, likelihood_path;

  for (slot_ = 0; slot_ < nslots_; ++slot_) {
      stream_name = data_in_port_->streaminfo(slot_).stream_name();
      likelihood_path = path_ + "/" + stream_name + ".hdf5";
      if (not path_exists(likelihood_path)){
          throw ProcessingConfigureError("The path for the model does not exists: " + likelihood_path, name());
      }
      model_[stream_name] = PoissonLikelihood::load_from_hdf5( path_ + "/" + stream_name + ".hdf5");


      std::vector<std::string> feats(model_[stream_name]->event_distribution().space().specification().names());
      feats.resize(model_[stream_name]->ndim_events());

      if(model_[stream_name]->ndim_events() != data_in_port_->prototype(slot_).ncolumns()){
          throw ProcessingConfigureError("There is not the same number of features between"
                                           " what was used to train model and the one used here."
                                           " \nModel features are : "
                                         + join(feats,", ")
                                         + "\nFalcon features are: "
                                         + join(data_in_port_->prototype(slot_).labels(), ", "));
      }

      for(uint i=0; i< feats.size(); i++){
          if(feats[i].compare(data_in_port_->prototype(slot_).labels()[i])!=0){
              throw ProcessingConfigureError("The features used to train the model seems "
                                             "different than the one used here. \nModel features are : "
                                             + join(feats,", ")
                                             + "\nFalcon features are: "
                                             + join(data_in_port_->prototype(slot_).labels(), ", "));
          }
      }

      events_.push_back({});
  }

  grid_size_ = model_.begin()->second->grid().size();

  data_out_port_->streaminfo(0).set_parameters(ColumnsType<double>::Parameters({"logL"}, grid_size_));
  data_out_port_->streaminfo(0).set_stream_rate(1/delta_t_());

  buffer_packet_size_ = data_in_port_->streaminfo(0).stream_rate()*delta_t_();
}

void MultiLikelihoodSource::Process(ProcessingContext &context){
    ColumnsType<double>::Data *data_in = nullptr;
    ColumnsType<double>::Data *data_out = nullptr;
    uint64_t hardware_ts;
    std::vector<double> logL(grid_size_);
    size_t npacket = 0;

    while (!context.terminated()) {

        for (slot_ = 0; slot_ < nslots_; ++slot_) {
            if (!data_in_port_->slot(slot_)->RetrieveData(data_in)) {
              break;
            }
            if(to_decode_->get()){
                std::copy(data_in->data().begin(),
                          data_in->data().end(),
                          std::back_inserter(events_[slot_]));
            }
            if(slot_==0 and npacket == 0){
                hardware_ts = data_in->hardware_timestamp();
            }

            data_in_port_->slot(slot_)->ReleaseData();
       }

       npacket++;
       if(npacket  == buffer_packet_size_){

           std::fill(logL.begin(), logL.end(), 0);

           for (slot_ = 0; slot_ < nslots_; ++slot_) {
               for(auto i: events_[slot_]){
                   LOG(UPDATE) << i;
               }
               model_[data_in_port_->streaminfo(slot_).stream_name()]->logL(events_[slot_].data(),
                                                                            events_[slot_].size(),
                                                                            delta_t_(),
                                                                            logL.data());
               events_[slot_].clear();
           }
           npacket =0;
           data_out = data_out_port_->slot(0)->ClaimData(false);
           data_out->set_data_column("logL", logL);
           data_out->set_hardware_timestamp(hardware_ts);
           data_out->set_source_timestamp();
           data_out_port_->slot(0)->PublishData();
       }

    }
}

REGISTERPROCESSOR(MultiLikelihoodSource)
