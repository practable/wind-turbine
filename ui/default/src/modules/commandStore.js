//Store for sending commands through the dataSocket


const commandStore = {
    state: () => ({
        dataSocket: null,
        //currentMode: 'stop',     //'start', 'pulse'
        //currentState: 'STATE_WAIT',      //reported state from hardware, do I need this in the UI?
        fan: {
            'set': 0, 
            'reported': 0, 
            'max':100, 
            'min':0, 
            'step':1,       //for the input slider only, buttons can make the step smaller
        },
        pitch: {
            'set': 0, 
            'reported': 0, 
            'max':100, 
            'min':0, 
            'step':1,       //for the input slider only, buttons can make the step smaller
        },
        yaw:{
            'set': 0, 
            'reported': 0, 
            'max':100, 
            'min':0, 
            'step':1,       //for the input slider only, buttons can make the step smaller
        }
       }),
       mutations:{
        SET_DATA_SOCKET(state, socket){
            state.dataSocket = socket;
        },
        // SET_STOP(state){
        //     console.log('STOP MODE SET');
        //     state.currentMode = 'stop';
        // },
        COMMAND_STOP(state){
            console.log('STOP COMMAND SENT');
            if(state.dataSocket != null){
                state.dataSocket.send(JSON.stringify({
                    set: "stop"
                }));
            }
        },
        UPDATE_SPEED(state, val){
            state.fan.set = Number(val);
        },
        UPDATE_PITCH(state, val){
            state.pitch.set = Number(val);
        },
        UPDATE_YAW(state, val){
            state.yaw.set = Number(val);
        },
        COMMAND_UPDATE_SPEED(state){
            console.log('sending command to update speed = ' + state.fan.set)
            if(state.dataSocket != null){
                state.dataSocket.send(JSON.stringify({
                    set: "speed",
                    to: state.fan.set
                }));
            }
        },
        COMMAND_UPDATE_PITCH(state){
            console.log('sending command to update pitch = ' + state.pitch.set)
            if(state.dataSocket != null){
                state.dataSocket.send(JSON.stringify({
                    set: "pitch",
                    to: state.pitch.set
                }));
            }
        },
        COMMAND_UPDATE_YAW(state){
            console.log('sending command to update yaw = ' + state.yaw.set)
            if(state.dataSocket != null){
                state.dataSocket.send(JSON.stringify({
                    set: "yaw",
                    to: state.yaw.set
                }));
            }
        },
        //HERE
        
        SET_REPORTED_SPEED(state, val){
            state.fan.reported = val;
        },
        SET_REPORTED_PITCH(state, val){
            state.pitch.reported = val;
        },
        SET_REPORTED_YAW(state, val){
            state.yaw.reported = val;
        },
       },
       actions:{
        setDataSocket(context, socket){
            context.commit("SET_DATA_SOCKET", socket);
        },
        // setModeStop(context){
        //     context.commit('SET_STOP');
        // },
        sendCommandStop(context){
            context.commit('COMMAND_STOP');
        },
        updateSpeed(context, val){
            let to_set = val;
            if(val < context.getters.getSpeedMin){
                to_set = context.getters.getSpeedMin;
            } else if(val > context.getters.getSpeedMax){
                to_set = context.getters.getSpeedMax;
            }
            context.commit('UPDATE_SPEED', to_set);
        },
        updatePitch(context, val){
            let to_set = val;
            if(val < context.getters.getPitchMin){
                to_set = context.getters.getPitchMin;
            } else if(val > context.getters.getPitchMax){
                to_set = context.getters.getPitchMax;
            }
            context.commit('UPDATE_PITCH', to_set);
        },
        updateYaw(context, val){
            let to_set = val;
            if(val < context.getters.getYawMin){
                to_set = context.getters.getYawMin;
            } else if(val > context.getters.getYawMax){
                to_set = context.getters.getYawMax;
            }
            context.commit('UPDATE_YAW', to_set);
        },
        sendCommandUpdateSpeed(context){
            context.commit('COMMAND_UPDATE_SPEED');
            //context.commit('SET_REPORTED_DRIVING_FREQUENCY', context.getters.getDrivingFrequency)   //TEMP for setting a value from hardware
        },
        sendCommandUpdatePitch(context){
            context.commit('COMMAND_UPDATE_PITCH');
            //context.commit('SET_REPORTED_AMPLITUDE', context.getters.getAmplitude)   //TEMP for setting a value from hardware
        },
        sendCommandUpdateYaw(context){
            context.commit('COMMAND_UPDATE_YAW');
            //context.commit('SET_REPORTED_BRIGHTNESS', context.getters.getBrightness)   //TEMP for setting a value from hardware
        },
        setReportedSpeed(context, val){
            context.commit('SET_REPORTED_SPEED', val);
        },
        setReportedPitch(context, val){
            context.commit('SET_REPORTED_PITCH', val);
        },
        setReportedYaw(context, val){
            context.commit('SET_REPORTED_YAW', val);
        },
        

       },
       getters:{
        getDataSocket(state){
            return state.dataSocket;
        },
        // getCurrentMode(state){
        //     return state.currentMode;
        // },
        getSpeedMin(state){
            return state.fan.min;
        },
        getSpeedMax(state){
            return state.fan.max;
        },
        getSpeedStep(state){
            return state.fan.step;
        },
        getSpeed(state){
            return state.fan.set;
        },
        getReportedSpeed(state){
            return state.fan.reported;
        },
        getPitch(state){
            return state.pitch.set;
        },
        getPitchMin(state){
            return state.pitch.min;
        },
        getPitchMax(state){
            return state.pitch.max;
        },
        getPitchStep(state){
            return state.pitch.step;
        },
        getReportedPitch(state){
            return state.pitch.reported;
        },
        getYawMin(state){
            return state.yaw.min;
        },
        getYawMax(state){
            return state.yaw.max;
        },
        getYawStep(state){
            return state.yaw.step;
        },
        getYaw(state){
            return state.yaw.set;
        },
        getReportedYaw(state){
            return state.yaw.reported;
        },
          
       },  
  
  }

  export default commandStore;