//Store for sending commands through the dataSocket


const commandStore = {
    state: () => ({
        dataSocket: null,
        //currentMode: 'stop',     //'start', 'pulse'
        //currentState: 'STATE_WAIT',      //reported state from hardware, do I need this in the UI?
        fan: {
            'set': 23, 
            'reported': 23, 
            'max':50,               //at least a temporary limit during prototype testing
            'min':23, 
            'step':1,       //smallest step that the hardware can receive
            'updating': false
        },
        pitch: {
            'set': 0, 
            'reported': 0, 
            'max':26, 
            'min':0, 
            'step':1,       //smallest step that the hardware can receive
            'rangeDeg': 30,
            'startDeg': 60,
            'updating': false
        },
        yaw:{
            'set': 0, 
            'reported': 0, 
            'max':140, 
            'min':0, 
            'step':1,       //smallest step that the hardware can receive
            'rangeDeg': 90,
            'startDeg': 0,
            'updating': false           
        }
       }),
       mutations:{
        SET_DATA_SOCKET(state, socket){
            state.dataSocket = socket;
        },
        COMMAND_STOP(state){
            console.log('STOP COMMAND SENT');
            if(state.dataSocket != null){
                state.dataSocket.send(JSON.stringify({
                    set: "state",
                    to: "stop"
                }));
            }
        },
        COMMAND_BUMP(state){
            console.log('BUMP COMMAND SENT');
            if(state.dataSocket != null){
                state.dataSocket.send(JSON.stringify({
                    set: "bump"
                }));
            }
        },
        UPDATE_SPEED(state, val){
            state.fan.set = Number(val);
        },
        SET_MAX_SPEED(state, val){
            state.fan.max = Number(val);
        },
        SET_MIN_SPEED(state, val){
            state.fan.min = Number(val);
        },
        UPDATE_PITCH(state, val){
            state.pitch.set = Number(val);
        },
        SET_MAX_PITCH(state, val){
            state.pitch.max = Number(val);
        },
        SET_MIN_PITCH(state, val){
            state.pitch.min = Number(val);
        },
        SET_RANGE_PITCH(state, val){
            state.pitch.rangeDeg = val;
        },
        SET_START_PITCH(state, val){
            state.pitch.startDeg = val;
        },
        UPDATE_YAW(state, val){
            state.yaw.set = Number(val);
        },
        SET_MAX_YAW(state, val){
            state.yaw.max = Number(val);
        },
        SET_MIN_YAW(state, val){
            state.yaw.min = Number(val);
        },
        SET_RANGE_YAW(state, val){
            state.yaw.rangeDeg = val;
        },
        SET_START_YAW(state, val){
            state.yaw.startDeg = val;
        },
        COMMAND_UPDATE_SPEED(state){
            console.log('sending command to update speed = ' + state.fan.set)
            if(state.dataSocket != null){
                state.dataSocket.send(JSON.stringify({
                    set: "fan",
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
        SET_REPORTED_SPEED(state, val){
            state.fan.reported = Number(val);
        },
        SET_REPORTED_PITCH(state, val){
            state.pitch.reported = Number(val);
        },
        SET_REPORTED_YAW(state, val){
            state.yaw.reported = Number(val);
        },
        SET_SPEED_UPDATING(state, b){
            state.fan.updating = b;
        },
        SET_PITCH_UPDATING(state, b){
            state.pitch.updating = b;
        },
        SET_YAW_UPDATING(state, b){
            state.yaw.updating = b;
        }
       },
       actions:{
        setDataSocket(context, socket){
            context.commit("SET_DATA_SOCKET", socket);
        },
        sendCommandStop(context){
            context.commit('COMMAND_STOP');
        },
        sendCommandBump(context){
            context.commit('COMMAND_BUMP');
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
        setMaxSpeed(context, val){
            context.commit('SET_MAX_SPEED', val)
        },
        setMinSpeed(context, val){
            context.commit('SET_MIN_SPEED', val)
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
        setMaxPitch(context, val){
            context.commit('SET_MAX_PITCH', val)
        },
        setMinPitch(context, val){
            context.commit('SET_MIN_PITCH', val)
        },
        setRangePitch(context, val){
            context.commit('SET_RANGE_PITCH', val)
        },
        setStartPitch(context, val){
            context.commit('SET_START_PITCH', val)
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
        setMaxYaw(context, val){
            context.commit('SET_MAX_YAW', val)
        },
        setMinYaw(context, val){
            context.commit('SET_MIN_YAW', val)
        },
        setRangeYaw(context, val){
            context.commit('SET_RANGE_YAW', val)
        },
        setStartYaw(context, val){
            context.commit('SET_START_YAW', val)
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
        setSpeedUpdating(context, b){
            context.commit('SET_SPEED_UPDATING', b);
        },
        setPitchUpdating(context, b){
            context.commit('SET_PITCH_UPDATING', b);
        },
        setYawUpdating(context, b){
            context.commit('SET_YAW_UPDATING', b);
        },
        

       },
       getters:{
        getDataSocket(state){
            return state.dataSocket;
        },
        // getCurrentMode(state){
        //     return state.currentMode;
        // },
        getSpeed(state){
            return state.fan.set;
        },
        getSpeedPercentage(state){
            if(state.fan.set > state.fan.min){
                return 100*(state.fan.set - state.fan.min)/(state.fan.max - state.fan.min);
            } else{
                return 0;
            }
        },
        getSpeedMin(state){
            return state.fan.min;
        },
        getSpeedMax(state){
            return state.fan.max;
        },
        getSpeedStep(state){
            return state.fan.step;
        },
        getReportedSpeed(state){
            return state.fan.reported;
        },
        getReportedSpeedPercentage(state){
            if(state.fan.reported > state.fan.min){
                return 100*(state.fan.reported - state.fan.min)/(state.fan.max - state.fan.min);
            } else{
                return 0;
            }
        },
        isSpeedUpdating(state){
            return state.fan.updating;
        },
        getPitch(state){
            return state.pitch.set;
        },
        getPitchPercentage(state){
            if(state.pitch.set > state.pitch.min){
                return 100*(state.pitch.set - state.pitch.min)/(state.pitch.max - state.pitch.min);
            } else{
                return 0;
            }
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
        getReportedPitchPercentage(state){
            return 100*(state.pitch.reported - state.pitch.min)/(state.pitch.max - state.pitch.min);
        },
        getPitchInDeg(state){
            //return (Number(state.pitch.set)*(30/26) + 60);
            //assumes linear response across the range
            return (state.pitch.set - state.pitch.min)*state.pitch.rangeDeg/(state.pitch.max - state.pitch.min) + state.pitch.startDeg;
        },
        getReportedPitchInDeg(state){
            //return (Number(state.pitch.reported)*(30/26) + 60);
            return (state.pitch.reported - state.pitch.min)*state.pitch.rangeDeg/(state.pitch.max - state.pitch.min) + state.pitch.startDeg;
        },
        isPitchUpdating(state){
            return state.pitch.updating;
        },
        getYaw(state){
            return state.yaw.set;
        },
        getYawPercentage(state){
            if(state.yaw.set > state.yaw.min){
                return 100*(state.yaw.set - state.yaw.min)/(state.yaw.max - state.yaw.min);
            } else{
                return 0;
            }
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
        getReportedYaw(state){
            return state.yaw.reported;
        },
        getReportedYawPercentage(state){
            return 100*(state.yaw.reported - state.yaw.min)/(state.yaw.max - state.yaw.min);
        },
        getYawInDeg(state){
            //return (state.yaw.set)*90/140;
            return (state.yaw.set - state.yaw.min)*state.yaw.rangeDeg/(state.yaw.max - state.yaw.min) + state.yaw.startDeg;
        },
        getReportedYawInDeg(state){
            //return (state.yaw.reported)*90/140;
            return (state.yaw.reported - state.yaw.min)*state.yaw.rangeDeg/(state.yaw.max - state.yaw.min) + state.yaw.startDeg;
        },
        isYawUpdating(state){
            return state.yaw.updating;
        },
       },  
  
  }

  export default commandStore;