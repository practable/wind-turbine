//import Vue from 'vue';

const dataStore = {
   state: () => ({
     data: [],
     data_set_index: 0,
     isRecording: false,
     startTime: 0,         //updated on page load
     currentTime: 0,
     pitot: {
         "a": {
            "latest": 0,
            "average": 0
         },
         "b":{
            "latest": 0,
            "average": 0
         }
     },
     voltage: 0,
     fan_rpm: 0,
     turbine_rpm: 0
   }),
   mutations:{
      SET_IS_RECORDING(state, set){
         state.isRecording = set;
      },
      SET_DATASET_INDEX(state, set){
         state.data_set_index = set;
      },
      ADD_TO_DATASET_INDEX(state){
         state.data_set_index += 1;
      },
      CLEAR_ALL_DATA(state){
         state.data = [];
      },
      ADD_DATA(state, object){
         state.data.push(object);
      },
      DELETE_DATA(state, id){
         state.data.splice(id, 1);
      },
      SET_CURRENT_TIME(state, time){
         state.currentTime = time;
      },
      SET_START_TIME(state, time){
         state.startTime = time;
      },
      // pitot_obj => {"pitot": "a", "value": 1}
      SET_PITOT_LATEST(state, pitot_obj){
         state.pitot[pitot_obj['pitot']]['latest'] = pitot_obj['value'];
      },
      // pitot_obj => {"pitot": "a", "value": 1}
      SET_PITOT_AVERAGE(state, pitot_obj){
         state.pitot[pitot_obj['pitot']]['average'] = pitot_obj['value'];
      },
      SET_VOLTAGE(state, val){
         state.voltage = Number(val);
      },
      SET_FAN_RPM(state, val){
         state.fan_rpm = Number(val);
      },
      SET_TURBINE_RPM(state, val){
         state.turbine_rpm = Number(val);
      }

   },
   actions:{
      setIsRecording(context, value){
         context.commit('SET_IS_RECORDING', value);
      },
      setDatasetIndex(context, set){
         context.commit('SET_DATASET_INDEX', set);
      },
      addToDatasetIndex(context){
         context.commit('ADD_TO_DATASET_INDEX');
      },
      clearAllData(context){
         context.commit('CLEAR_ALL_DATA');
      },
      addData(context,object){
         context.commit('ADD_DATA', object);
      },
      deleteData (context, dataId) {
         context.commit('DELETE_DATA', dataId);
      },
      setCurrentTime(context, time){
         context.commit("SET_CURRENT_TIME", time);
      },
      setStartTime(context, time){
         context.commit("SET_START_TIME", time);
      },
      setPitotLatest(context, pitot_obj){
         context.commit("SET_PITOT_LATEST", pitot_obj);
      },
      setPitotAverage(context, pitot_obj){
         context.commit("SET_PITOT_AVERAGE", pitot_obj);
      },
      setVoltage(context, val){
         context.commit("SET_VOLTAGE", val);
      },
      setFanRPM(context, val){
         context.commit("SET_FAN_RPM", val);
      },
      setTurbineRPM(context, val){
         context.commit("SET_TURBINE_RPM", val);
      }
   },
   getters:{
      getData(state){
         return state.data;
      },
      getIsRecording(state){
         return state.isRecording;
      },
      getNumData(state){
         return state.data.length;
      },
      getDataSets(state){
         let datasets = helpers.GetDataSets(state.data);
         return datasets;
      },
      getDatasetIndex(state){
         return state.data_set_index;
      },
      getLatestDatasetIndex(state){
         let latest_data = state.data[state.data.length - 1];
         let index = latest_data.set;
         return index;
      },
      getCurrentTime(state){
         return state.currentTime;
      },
      getPitot(state){
         return state.pitot;
      },
      getVoltage(state){
         return state.voltage;
      },
      getFanRPM(state){
         return state.fan_rpm;
      },
      getTurbineRPM(state){
         return state.turbine_rpm;
      },
      getSecondsSinceStart(state){
         return (Number(state.currentTime) - Number(state.startTime)) / 1000.0;
      }
   }
      
}

export const helpers = {
   GetDataSets(data) {
      let datasets = [];   //array of arrays storing each separate dataset
      let next_dataset = [];
      let current_index = 0;
      data.forEach(d => {

         if(d.set == current_index + 1){
            datasets.push(next_dataset);
            current_index += 1;

            next_dataset = [];
         }

         next_dataset.push(d);
      })

      if(next_dataset.length > 0){
         datasets.push(next_dataset);
      }
      
      return datasets;
   }
}

export default dataStore