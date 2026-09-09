//Vue3 update

<template>
<div class='container-fluid m-2 practable-component'>
 
  <div class="row">
    
      <!-- CONTROL SLIDERS-->
      <div class="d-flex flex-column col-lg-8 align-items-center justify-content-start">
      
        <div class="d-flex flex-row align-items-center justify-content-center">
          <div class="col">
               <label class="control-toggle-label-before">Fan Speed</label>
              <div class="">
                <input class="hardware-control-slider" type="range" id="speed-slider" style="width: 75%;"
                    :min="getSpeedMin" 
                    :max="getSpeedMax" 
                    :step="getSpeedStep" 
                    v-model="speed" 
                    @mousedown="setDraggable(false)" 
                    @mouseup="setDraggable(true); sendCommandUpdateSpeed(); clearAllDangerLimits()" 
                    @mouseleave="setDraggable(true)">
              </div>
          </div>
             
              <div v-if="isMobile" class="d-flex flex-column mt-2">
                <button id="speed-step-negative-10" class="button-control-panel-small" aria-label="decrease speed by 10 percent" @click="() => {speed -= 2; sendCommandUpdateSpeed(); clearAllDangerLimits()}">--</button>
                <button id="speed-step-negative-1" class="button-control-panel-small" aria-label="decrease speed by 5 percent" @click="() => {speed -= 1; sendCommandUpdateSpeed(); clearAllDangerLimits()}">-</button>
              </div>
              <div v-else class="d-flex flex-column mt-2">
                <button id="speed-step-positive-1" class="button-control-panel-small" aria-label="increase speed by 1 step" @click="() => {speed += 1; sendCommandUpdateSpeed(); clearAllDangerLimits()}">+</button>
                <button id="speed-step-negative-1" class="button-control-panel-small" aria-label="decrease speed by 1 step" @click="() => {speed -= 1; sendCommandUpdateSpeed(); clearAllDangerLimits()}">-</button>
              </div>

              <seven-segment-display id="seven-segment-display-speed" 
                  :value="Math.round(getSpeedPercentage)"
                  :reportedValue="Math.round(getReportedSpeedPercentage)"
                  unit="%"
                  fontSize="1em"
                  width="100"
                  height="90"
                  digitWidth="25"
                  digitHeight="60"
                  NDigits="3"
                />

                <div v-if="isMobile" class="d-flex flex-column mt-2">
                  <button id="speed-step-positive-10" class="button-control-panel-small" aria-label="increase speed by 10 percent" @click="() => {speed += 2; sendCommandUpdateSpeed(); clearAllDangerLimits()}">++</button>
                  <button id="speed-step-positive-1" class="button-control-panel-small" aria-label="increase speed by 5 percent" @click="() => {speed += 1; sendCommandUpdateSpeed(); clearAllDangerLimits()}">+</button>
                </div>
        </div>
          

        <div class="d-flex flex-row align-items-center justify-content-center mt-2">
          <div class="col">
              <label class="control-toggle-label-before me-2">Pitch</label>
              <div class="">
                <input class="hardware-control-slider" type="range" id="pitch-slider" style="width: 75%;"
                    :min="getPitchMin" 
                    :max="getPitchMax" 
                    :step="getPitchStep" 
                    v-model="pitch" 
                    @mousedown="setDraggable(false)" 
                    @mouseup="setDraggable(true); sendCommandUpdatePitch()" 
                    @mouseleave="setDraggable(true)">
              </div>
          </div>
              
              <div v-if='isMobile' class="d-flex flex-column mt-2">
                <button id="pitch-step-negative-10" class="button-control-panel-small" aria-label="decrease pitch by 10 percent" @click="() => {pitch -= 3; sendCommandUpdatePitch()}">--</button>
                <button id="pitch-step-negative-1" class="button-control-panel-small" aria-label="decrease pitch by 3 percent" @click="() => {pitch -= 1; sendCommandUpdatePitch()}">-</button>
              </div>
              <div v-else class="d-flex flex-column mt-2">
                <button id="pitch-step-positive-1" class="button-control-panel-small" aria-label="increase pitch by 3 percent" @click="() => {pitch += 1; sendCommandUpdatePitch()}">+</button>
                <button id="pitch-step-negative-1" class="button-control-panel-small" aria-label="decrease pitch by 3 percent" @click="() => {pitch -= 1; sendCommandUpdatePitch()}">-</button>
              </div>

              <seven-segment-display id="seven-segment-display-pitch" 
                  :value="Math.round(getPitchPercentage)"
                  :reportedValue="Math.round(getReportedPitchPercentage)"
                  unit="%"
                  fontSize="1em"
                  width="100"
                  height="90"
                  digitWidth="25"
                  digitHeight="60"
                  NDigits="3"
                />

                <div v-if='isMobile' class="d-flex flex-column mt-2">
                <button id="pitch-step-positive-10" class="button-control-panel-small" aria-label="increase pitch by 10 percent" @click="() => {pitch += 3; sendCommandUpdatePitch()}">++</button>
                <button id="pitch-step-positive-1" class="button-control-panel-small" aria-label="increase pitch by 3 percent" @click="() => {pitch += 1; sendCommandUpdatePitch()}">+</button>
              </div>
        </div>


        <div class="d-flex flex-row align-items-center justify-content-center mt-2">
          <div class="col">
              <label class="control-toggle-label-before me-2">Yaw</label>
              <div class="">
                <input class="hardware-control-slider" type="range" id="yaw-slider" style="width: 75%;"
                    :min="getYawMin" 
                    :max="getYawMax" 
                    :step="getYawStep" 
                    v-model="yaw" 
                    @mousedown="setDraggable(false)" 
                    @mouseup="setDraggable(true); sendCommandUpdateYaw()" 
                    @mouseleave="setDraggable(true)">
              </div>
          </div>
              
              <div v-if='isMobile' class="d-flex flex-column mt-2">
                <button id="yaw-step-negative-10" class="button-control-panel-small" aria-label="decrease yaw by 10 percent" @click="() => {yaw -= 10; sendCommandUpdateYaw()}">--</button>
                <button id="yaw-step-negative-1" class="button-control-panel-small" aria-label="decrease yaw by 1 percent" @click="() => {yaw -= 1; sendCommandUpdateYaw()}">-</button>
              </div>
              <div v-else class="d-flex flex-column mt-2">
                <button id="yaw-step-positive-1" class="button-control-panel-small" aria-label="increase yaw by 1 percent" @click="() => {yaw += 1; sendCommandUpdateYaw()}">+</button>
                <button id="yaw-step-negative-1" class="button-control-panel-small" aria-label="decrease yaw by 1 percent" @click="() => {yaw -= 1; sendCommandUpdateYaw()}">-</button>
              </div>

              <seven-segment-display id="seven-segment-display-yaw" 
                  :value="Math.round(getYawPercentage)"
                  :reportedValue="Math.round(getReportedYawPercentage)"
                  unit="%"
                  fontSize="1em"
                  width="100"
                  height="90"
                  digitWidth="25"
                  digitHeight="60"
                  NDigits="3"
                />

                <div v-if='isMobile' class="d-flex flex-column mt-2">
                <button id="yaw-step-positive-10" class="button-control-panel-small" aria-label="increase yaw by 10 percent" @click="() => {yaw += 10; sendCommandUpdateYaw()}">++</button>
                <button id="yaw-step-positive-1" class="button-control-panel-small" aria-label="increase yaw by 1 percent" @click="() => {yaw += 1; sendCommandUpdateYaw()}">+</button>
              </div>
        </div>

            

      </div>


      <!-- MODE BUTTONS-->
      <div class="d-flex flex-column col-lg-4 align-items-center justify-content-start">
        <!-- STOP WAS ORIGINALLY A STATE THAT COULD BE SENT, BUT THIS HAS BEEN REMOVED FROM FIRMWARE, SO NOW STOP BUTTON SHOULD JUST SEND FAN SPEED COMMAND 0-->
         <!-- SIMILARLY, THERE IS NO LONGER A START STATE THAT CAN RESTART WITH THE SPEED THAT WAS PREVIOUSLY SET, SO REMOVE START BUTTON COMPLETELY-->
          <!-- <button type="button" class="button-hardware-command button-hardware-warning" id="stop-command-button" @click="sendCommandStop">Stop</button> -->
          <button type="button" class="button-hardware-command button-hardware-warning" id="stop-command-button" @click="() => {speed = 0; sendCommandUpdateSpeed(); clearAllDangerLimits()}">Stop</button>
          <!-- <button type="button" class="button-hardware-command" id="bump-command-button" @click="sendCommandBump">Gust</button> -->
           <!-- <button type="button" class="button-hardware-command button-hardware-primary" id="start-command-button" @click="sendCommandUpdateSpeed">Start</button> -->
      
          <!-- LIMIT REACHED DANGER BOX-->
          <div v-if="limitDangerSpeed.triggered" class="alert alert-danger d-flex align-items-center alert-dismissible fade show" role="alert">
          <!-- <svg xmlns="http://www.w3.org/2000/svg" width="36" height="36" fill="currentColor" class="bi bi-exclamation-triangle" viewBox="0 0 16 16">
            <path d="M7.938 2.016A.13.13 0 0 1 8.002 2a.13.13 0 0 1 .063.016.15.15 0 0 1 .054.057l6.857 11.667c.036.06.035.124.002.183a.2.2 0 0 1-.054.06.1.1 0 0 1-.066.017H1.146a.1.1 0 0 1-.066-.017.2.2 0 0 1-.054-.06.18.18 0 0 1 .002-.183L7.884 2.073a.15.15 0 0 1 .054-.057m1.044-.45a1.13 1.13 0 0 0-1.96 0L.165 13.233c-.457.778.091 1.767.98 1.767h13.713c.889 0 1.438-.99.98-1.767z"/>
            <path d="M7.002 12a1 1 0 1 1 2 0 1 1 0 0 1-2 0M7.1 5.995a.905.905 0 1 1 1.8 0l-.35 3.507a.552.552 0 0 1-1.1 0z"/>
          </svg> -->
          <button type="button" class="btn-close" data-bs-dismiss="alert" aria-label="Close" @click="clearDangerLimits('speed')"></button>
          <div>
            {{ limitDangerSpeed.message }}
          </div>
        </div>

        <div v-if="limitDangerGenerator.triggered" class="alert alert-danger d-flex align-items-center alert-dismissible fade show" role="alert">
          <!-- <svg xmlns="http://www.w3.org/2000/svg" width="36" height="36" fill="currentColor" class="bi bi-exclamation-triangle" viewBox="0 0 16 16">
            <path d="M7.938 2.016A.13.13 0 0 1 8.002 2a.13.13 0 0 1 .063.016.15.15 0 0 1 .054.057l6.857 11.667c.036.06.035.124.002.183a.2.2 0 0 1-.054.06.1.1 0 0 1-.066.017H1.146a.1.1 0 0 1-.066-.017.2.2 0 0 1-.054-.06.18.18 0 0 1 .002-.183L7.884 2.073a.15.15 0 0 1 .054-.057m1.044-.45a1.13 1.13 0 0 0-1.96 0L.165 13.233c-.457.778.091 1.767.98 1.767h13.713c.889 0 1.438-.99.98-1.767z"/>
            <path d="M7.002 12a1 1 0 1 1 2 0 1 1 0 0 1-2 0M7.1 5.995a.905.905 0 1 1 1.8 0l-.35 3.507a.552.552 0 0 1-1.1 0z"/>
          </svg> -->
          <button type="button" class="btn-close" data-bs-dismiss="alert" aria-label="Close" @click="clearDangerLimits('voltage')"></button>
          <div>
            {{ limitDangerGenerator.message }}
          </div>
        </div>

        <div v-if="limitDangerAcceleration.triggered" class="alert alert-danger d-flex align-items-center alert-dismissible fade show" role="alert">
          <!-- <svg xmlns="http://www.w3.org/2000/svg" width="36" height="36" fill="currentColor" class="bi bi-exclamation-triangle" viewBox="0 0 16 16">
            <path d="M7.938 2.016A.13.13 0 0 1 8.002 2a.13.13 0 0 1 .063.016.15.15 0 0 1 .054.057l6.857 11.667c.036.06.035.124.002.183a.2.2 0 0 1-.054.06.1.1 0 0 1-.066.017H1.146a.1.1 0 0 1-.066-.017.2.2 0 0 1-.054-.06.18.18 0 0 1 .002-.183L7.884 2.073a.15.15 0 0 1 .054-.057m1.044-.45a1.13 1.13 0 0 0-1.96 0L.165 13.233c-.457.778.091 1.767.98 1.767h13.713c.889 0 1.438-.99.98-1.767z"/>
            <path d="M7.002 12a1 1 0 1 1 2 0 1 1 0 0 1-2 0M7.1 5.995a.905.905 0 1 1 1.8 0l-.35 3.507a.552.552 0 0 1-1.1 0z"/>
          </svg> -->
          <button type="button" class="btn-close" data-bs-dismiss="alert" aria-label="Close" @click="clearDangerLimits('acceleration')"></button>
          <div>
            {{ limitDangerAcceleration.message }}
          </div>
        </div>


        <!-- LIMIT REACHED WARNING BOX-->
        <div v-if="limitWarningSpeed.triggered" class="alert alert-warning d-flex align-items-center alert-dismissible fade show" role="alert">
          <!-- <svg xmlns="http://www.w3.org/2000/svg" width="36" height="36" fill="currentColor" class="bi bi-exclamation-triangle" viewBox="0 0 16 16">
            <path d="M7.938 2.016A.13.13 0 0 1 8.002 2a.13.13 0 0 1 .063.016.15.15 0 0 1 .054.057l6.857 11.667c.036.06.035.124.002.183a.2.2 0 0 1-.054.06.1.1 0 0 1-.066.017H1.146a.1.1 0 0 1-.066-.017.2.2 0 0 1-.054-.06.18.18 0 0 1 .002-.183L7.884 2.073a.15.15 0 0 1 .054-.057m1.044-.45a1.13 1.13 0 0 0-1.96 0L.165 13.233c-.457.778.091 1.767.98 1.767h13.713c.889 0 1.438-.99.98-1.767z"/>
            <path d="M7.002 12a1 1 0 1 1 2 0 1 1 0 0 1-2 0M7.1 5.995a.905.905 0 1 1 1.8 0l-.35 3.507a.552.552 0 0 1-1.1 0z"/>
          </svg> -->
          <button type="button" class="btn-close" data-bs-dismiss="alert" aria-label="Close" @click="clearWarningLimits('speed')"></button>
          <div>
            {{ limitWarningSpeed.message }}
          </div>
        </div>

        <div v-if="limitWarningGenerator.triggered" class="alert alert-warning d-flex align-items-center alert-dismissible fade show" role="alert">
          <!-- <svg xmlns="http://www.w3.org/2000/svg" width="36" height="36" fill="currentColor" class="bi bi-exclamation-triangle" viewBox="0 0 16 16">
            <path d="M7.938 2.016A.13.13 0 0 1 8.002 2a.13.13 0 0 1 .063.016.15.15 0 0 1 .054.057l6.857 11.667c.036.06.035.124.002.183a.2.2 0 0 1-.054.06.1.1 0 0 1-.066.017H1.146a.1.1 0 0 1-.066-.017.2.2 0 0 1-.054-.06.18.18 0 0 1 .002-.183L7.884 2.073a.15.15 0 0 1 .054-.057m1.044-.45a1.13 1.13 0 0 0-1.96 0L.165 13.233c-.457.778.091 1.767.98 1.767h13.713c.889 0 1.438-.99.98-1.767z"/>
            <path d="M7.002 12a1 1 0 1 1 2 0 1 1 0 0 1-2 0M7.1 5.995a.905.905 0 1 1 1.8 0l-.35 3.507a.552.552 0 0 1-1.1 0z"/>
          </svg> -->
          <button type="button" class="btn-close" data-bs-dismiss="alert" aria-label="Close" @click="clearWarningLimits('voltage')"></button>
          <div>
            {{ limitWarningGenerator.message }}
          </div>
        </div>

        <div v-if="limitWarningAcceleration.triggered" class="alert alert-warning d-flex align-items-center alert-dismissible fade show" role="alert">
          <!-- <svg xmlns="http://www.w3.org/2000/svg" width="36" height="36" fill="currentColor" class="bi bi-exclamation-triangle" viewBox="0 0 16 16">
            <path d="M7.938 2.016A.13.13 0 0 1 8.002 2a.13.13 0 0 1 .063.016.15.15 0 0 1 .054.057l6.857 11.667c.036.06.035.124.002.183a.2.2 0 0 1-.054.06.1.1 0 0 1-.066.017H1.146a.1.1 0 0 1-.066-.017.2.2 0 0 1-.054-.06.18.18 0 0 1 .002-.183L7.884 2.073a.15.15 0 0 1 .054-.057m1.044-.45a1.13 1.13 0 0 0-1.96 0L.165 13.233c-.457.778.091 1.767.98 1.767h13.713c.889 0 1.438-.99.98-1.767z"/>
            <path d="M7.002 12a1 1 0 1 1 2 0 1 1 0 0 1-2 0M7.1 5.995a.905.905 0 1 1 1.8 0l-.35 3.507a.552.552 0 0 1-1.1 0z"/>
          </svg> -->
          <button type="button" class="btn-close" data-bs-dismiss="alert" aria-label="Close" @click="clearWarningLimits('acceleration')"></button>
          <div>
            {{ limitWarningAcceleration.message }}
          </div>
        </div>
      
      </div>


  </div>

   <div class="d-flex flex-row align-items-start justify-content-start">
      <popup-help class="me-2" id="popup-help-control-panel">
            <template v-slot:header>
                <h5> Control Panel Help </h5>
            </template>
            <template v-slot:body>
                Update the fan speed, pitch or yaw using the buttons or slider. If values are displayed in orange that means the set value and reported value are not 
                yet equal as the update is in progress. The 'Stop' button will switch off the fan, but will leave pitch and yaw in their current positions. 
                After stopping the fan, to get it started again simply make a change to the fan speed using the buttons or slider.
                <br>
                Values are displayed here as a percentage of the maximum values that can be set. For pitch and yaw, the (approximate) set position in degrees can be seen in the 
                data display panel.
                <br>

            </template>
        </popup-help>
  </div>

</div>
</template>

<script>
import { mapGetters, mapActions } from 'vuex';
import PopupHelp from './elements/PopupHelp.vue';
import SevenSegmentDisplay from './elements/SevenSegmentDisplay.vue';

export default {

  name: 'ControlPanel',
  data () {
    return {
      dataSocket: null,
      limitWarningSpeed: {triggered: false, message: '', timeout: true, delay: 2000, id: ''},
      limitWarningGenerator: {triggered: false, message: '', timeout: true, delay: 2000, id: ''},
      limitWarningAcceleration: {triggered: false, message: '', timeout: true, delay: 2000, id: ''},
      limitDangerSpeed: {triggered: false, message: '', timeout: false, delay: 0, id: ''},
      limitDangerGenerator: {triggered: false, message: '', timeout: false, delay: 0, id: ''},
      limitDangerAcceleration: {triggered: false, message: '', timeout: false, delay: 0, id: ''},

      firstMessageReceived: false,
    }
  },
  components: {
    PopupHelp,
    SevenSegmentDisplay
  },
  computed:{
    ...mapGetters([
      'getDataSocket',
      'getDataURLObtained',
      'getDataURL',
      'getSpeed',
      'getSpeedPercentage',
      'getSpeedMin',
      'getSpeedMax',
      'getSpeedStep',
      'getReportedSpeed',
      'getReportedSpeedPercentage',
      'getPitch',
      'getPitchPercentage',
      'getPitchMin',
      'getPitchMax',
      'getPitchStep',
      'getReportedPitch',
      'getReportedPitchPercentage',
      'getYaw',
      'getYawPercentage',
      'getYawMin',
      'getYawMax',
      'getYawStep',
      'getReportedYaw',
      'getReportedYawPercentage',
      'getPitot',
      'isMobile',
      'getConfigJSON'
    ]),
    yaw: {
			get(){
				return this.getYaw;
			},
			set(val){
				this.updateYaw(val);
			}
		},
    pitch: {
			get(){
				return this.getPitch;
			},
			set(val){
				this.updatePitch(val);
			}
		},
    speed: {
			get(){
				return this.getSpeed;
			},
			set(val){
				this.updateSpeed(val);
			}
		},

  },
  watch:{
    // getDataURLObtained(obtained){
    //     try{
    //       if(obtained){
    //         this.connect();	
    //       } else{
    //         console.log('disconnecting: ');
    //       }
				
		// 	} catch(e){
		// 		console.log(e);
		// 	}
		// },
    getDataURL(newUrl){
      if (newUrl) this.connect();
      else this.disconnect();
    },
    getConfigJSON(config){
			if(config.name != undefined){
				try{
          this.setMaxSpeed(parseFloat(config.parameters.ui.fanMax));
          this.setMinSpeed(parseFloat(config.parameters.ui.fanMin));
          this.setMaxPitch(parseFloat(config.parameters.ui.pitchMax));
          this.setMinPitch(parseFloat(config.parameters.ui.pitchMin));
          this.setMaxYaw(parseFloat(config.parameters.ui.yawMax));
          this.setMinYaw(parseFloat(config.parameters.ui.yawMin));

          //set the new range and start degree parameters
          this.setRangePitch(parseFloat(config.parameters.ui.pitchRangeDeg));
          this.setStartPitch(parseFloat(config.parameters.ui.pitchStartDeg));
          this.setRangeYaw(parseFloat(config.parameters.ui.yawRangeDeg));
          this.setStartYaw(parseFloat(config.parameters.ui.yawStartDeg));
          console.log('config parameters set')
          console.log(`Pitch range = ${parseFloat(config.parameters.ui.pitchRangeDeg)}`)
				} catch(e){
					console.log('config missing, parameters remain at default');
					//this.setServoMaxPosition(0); //the default of 10% set in the vuex store is not changed
				}
			} else{
				console.log('incorrect config, parameters remain at default');
				//this.setServoMaxPosition(0); //the default of 10% set in the vuex store is not changed
			}
		}
  },
  created(){
      
  },
  beforeUnmount(){                  
    this.disconnect();
    //window.removeEventListener('keydown', this.hotkey, false);
  },
  mounted(){
      

  },
  methods: {
    ...mapActions([
        'setDraggable',
        'sendCommandStop',
        'sendCommandBump',
        'updateSpeed',
        'setMaxSpeed',
        'setMinSpeed',
        'updatePitch',
        'setMaxPitch',
        'setMinPitch',
        'setRangePitch',
        'setStartPitch',
        'updateYaw',
        'setMaxYaw',
        'setMinYaw',
        'setRangeYaw',
        'setStartYaw',
        'sendCommandUpdateSpeed',
        'sendCommandUpdatePitch',
        'sendCommandUpdateYaw',
        'setCurrentTime',
        'setStartTime',
        'setPitotLatest',
        'setVoltage',
        'setReportedPitch',
        'setReportedYaw',
        'setReportedSpeed',
        'setFanRPM',
        'setTurbineRPM',
        //'getMappingOfFanRPM'
        
    ]),
    getApproximateFanRPM(speed){
      //RETURNS A FAN RPM FROM THE LINEAR RELATIONSHIP IDENTIFIED THROUGH PRE-RECORDED MEASUREMENTS OF FAN RPM TO ESC SIGNAL
      if(speed > this.getSpeedMin){
        return Math.round(speed*71.551 - 891.08);
      } else{
        return 0;
      }
      
    },
      // sendMessage(){
      //   //this.getDataSocket.send(JSON.stringify(this.message));
      //   this.getDataSocket.send(this.message);
      // },
      clearWarningLimits(limit_to_clear){
        if(limit_to_clear == 'speed'){
          this.limitWarningSpeed.triggered = false;
          this.limitWarningSpeed.message = '';
        } else if(limit_to_clear == 'voltage'){
          this.limitWarningGenerator.triggered = false;
          this.limitWarningGenerator.message = '';
        } else if(limit_to_clear == 'acceleration'){
          this.limitWarningAcceleration.triggered = false;
          this.limitWarningAcceleration.message = '';
        }
      },
      clearDangerLimits(limit_to_clear){
        if(limit_to_clear == 'speed'){
          this.limitDangerSpeed.triggered = false;
          this.limitDangerSpeed.message = '';
        } else if(limit_to_clear == 'voltage'){
          this.limitDangerGenerator.triggered = false;
          this.limitDangerGenerator.message = '';
        } else if(limit_to_clear == 'acceleration'){
          this.limitDangerAcceleration.triggered = false;
          this.limitDangerAcceleration.message = '';
        }
    
      },
      clearAllDangerLimits(){
        this.clearDangerLimits('speed');
        this.clearDangerLimits('voltage');
        this.clearDangerLimits('acceleration');
      },
      disconnect(){
        const ws = this.dataSocket;
        this.dataSocket = null;
        if (!ws) return;

        ws.onopen = null;
        ws.onmessage = null;
        ws.onclose = null;
        ws.onerror = null;

        try { ws.close(); } catch(e) { /* already closing */ }
      },
      connect(){
          let _this = this;
          //if there is a pre-existing datasocket, then close it first
          this.disconnect();
          // if(this.getDataSocket){
          //   console.log('close existing datasocket before making new one');
          //   this.getDataSocket.close();
          // }
          
          this.dataSocket = new WebSocket(this.getDataURL);
          this.$store.dispatch('setDataSocket', this.dataSocket);

          this.dataSocket.onopen = () =>  {
             console.log('data socket connected');
          };

          this.dataSocket.onmessage = (event) =>  {
              try {
                  
                let response = JSON.parse(event.data);
                // only attempt to do anything with messages that contain the payload object
                // other received messages are for status and the app shouldn't attempt to use them for now at least
                if(response.payload){
                  let time = response.payload.meta.time[0];
                  let pitch = response.payload.servo.pitch;
                  let yaw = response.payload.servo.yaw;
                  let speed = response.payload.fan.speed;
                  let pitot_a = response.payload.air.speed == null ? 0 : response.payload.air.speed;
                  let voltage = response.payload.gen.volts;
                  let fan_rpm = this.getApproximateFanRPM(speed);  //NO DIRECT MEASURE OF THIS IN FIRMWARE, SO AM USING A MEASURED RELATIONSHIP
                  let turbine_rpm = response.payload.gen.freq*60;   //frequency is in hertz so convert to RPM as used in the UI
                  if(time != null){
                    //should only run on the first message received to set the time associated with this first message.
                    //This will reset when the page is refreshed and this component reloaded.
                    if(!this.firstMessageReceived){
                      this.setStartTime(time);
                      this.updatePitch(pitch);
                      this.updateYaw(yaw);
                      this.updateSpeed(speed);
                      this.firstMessageReceived = true;
                    }
                    this.setCurrentTime(time);
                    this.setPitotLatest({"pitot": "a", "value": pitot_a});
                    this.setVoltage(voltage);
                    this.setReportedPitch(pitch);
                    this.setReportedYaw(yaw);
                    this.setReportedSpeed(speed);
                    this.setFanRPM(fan_rpm);            //THIS EFFECTIVELY USES A MAPPING OF PRE-RECORDED FAN SPEEDS FOR KNOWN ESC SIGNALS
                    this.setTurbineRPM(turbine_rpm);
                  }
                } else if(Object.keys(response).includes('INFO')){
                  console.log('limit warning: ' + response['type'])

                  if(response['type'] == 'speed'){
                    _this.limitWarningSpeed.triggered = true;
                    _this.limitWarningSpeed.message = response['INFO'];
                    if(_this.limitWarningSpeed.timeout){
                      if(_this.limitWarningSpeed.id != ''){
                        clearTimeout(_this.limitWarningSpeed.id);
                      }
                      _this.limitWarningSpeed.id = setTimeout(() => {
                        _this.limitWarningSpeed.triggered = false;
                        _this.limitWarningSpeed.message = '';
                      }, _this.limitWarningSpeed.delay);
                    }
                  } else if(response['type'] == 'voltage'){
                    _this.limitWarningGenerator.triggered = true;
                    _this.limitWarningGenerator.message = response['INFO'];
                    if(_this.limitWarningGenerator.timeout){
                      if(_this.limitWarningGenerator.id != ''){
                        clearTimeout(_this.limitWarningGenerator.id);
                      }
                      _this.limitWarningGenerator.id = setTimeout(() => {
                        _this.limitWarningGenerator.triggered = false;
                        _this.limitWarningGenerator.message = '';
                      }, _this.limitWarningGenerator.delay);
                    }
                  } else if(response['type'] == 'acceleration'){
                    _this.limitWarningAcceleration.triggered = true;
                    _this.limitWarningAcceleration.message = response['INFO'];
                    if(_this.limitWarningAcceleration.timeout){
                      if(_this.limitWarningAcceleration.id != ''){
                        clearTimeout(_this.limitWarningAcceleration.id);
                      }
                      _this.limitWarningAcceleration.id = setTimeout(() => {
                        _this.limitWarningAcceleration.triggered = false;
                        _this.limitWarningAcceleration.message = '';
                      }, _this.limitWarningAcceleration.delay);
                    }
                  }

                } else if(Object.keys(response).includes('WARNING')){
                  console.log('limit reached: ' + response['type'])
                  if(response['type'] == 'speed'){
                    _this.limitDangerSpeed.triggered = true;
                    _this.limitDangerSpeed.message = response['WARNING'];
                    if(_this.limitDangerSpeed.timeout){
                      if(_this.limitDangerSpeed.id != ''){
                        clearTimeout(_this.limitDangerSpeed.id);
                      }
                      _this.limitDangerSpeed.id = setTimeout(() => {
                        _this.limitDangerSpeed.triggered = false;
                        _this.limitDangerSpeed.message = '';
                      }, _this.limitDangerSpeed.delay);
                    }
                  } else if(response['type'] == 'voltage'){
                    _this.limitDangerGenerator.triggered = true;
                    _this.limitDangerGenerator.message = response['WARNING'];
                    if(_this.limitDangerGenerator.timeout){
                      if(_this.limitDangerGenerator.id != ''){
                        clearTimeout(_this.limitDangerGenerator.id);
                      }
                      _this.limitDangerGenerator.id = setTimeout(() => {
                        _this.limitDangerGenerator.triggered = false;
                        _this.limitDangerGenerator.message = '';
                      }, _this.limitDangerGenerator.delay);
                    }
                  } else if(response['type'] == 'acceleration'){
                    _this.limitDangerAcceleration.triggered = true;
                    _this.limitDangerAcceleration.message = response['WARNING'];
                    if(_this.limitDangerAcceleration.timeout){
                      if(_this.limitDangerAcceleration.id != ''){
                        clearTimeout(_this.limitDangerAcceleration.id);
                      }
                      _this.limitDangerAcceleration.id = setTimeout(() => {
                        _this.limitDangerAcceleration.triggered = false;
                        _this.limitDangerAcceleration.message = '';
                      }, _this.limitDangerAcceleration.delay);
                    }
                  }
                }
                
              } catch (e) {
                  console.log(e)
              }
          }
      },
  }
}
</script>

<style scoped>
/* LARGE SCREENS */
@media only screen and (min-width: 992px){
.control-toggle-container{
  width: 4em;
  height: 2em;
}

.control-toggle-label-before{
  font-size: 1.25em;
  width: 8ch;
  padding-right: 0.5em;
  text-align: right;
}

.control-toggle-label-after{
  font-size: 1.25em;
  width: 8ch;
  padding-left: 0.5em;
  text-align: left;
}

#toggle-pulse-button{
  width: 4em;
  height:2em;
}
#toggle-start-button{
  width: 4em;
  height:2em;
}

.button-control-panel{
    background-color: var(--background-color-secondary);
    color: var(--text-color);
    border-width: 1px;
    border-style: solid;
    border-color: var(--button-color-secondary);
    border-radius: 4px;
    text-align: center;
    text-decoration: none;
    display: inline-block;
    font-size: 1.5rem;
    margin: 8px 8px;
    padding: 0px 0px;
    transition-duration: 0.2s;
    cursor: pointer;
    width: 80px;
    height: 80px;
    min-width: 40px;
    min-height: 40px;
    max-height: 80px;
    max-width: 80px;
}

.button-control-panel:hover{
    background-color: var(--button-color-hover);
    color: var(--text-color-hover);
}

.button-control-panel-small{
    background-color: var(--background-color-secondary);
    color: var(--text-color);
    border-width: 1px;
    border-style: solid;
    border-color: var(--button-color-secondary);
    border-radius: 4px;
    text-align: center;
    text-decoration: none;
    display: inline-block;
    font-size: 1rem;
    margin: 4px 4px;
    padding: 0px 0px;
    transition-duration: 0.2s;
    cursor: pointer;
    width: 40px;
    height: 40px;
    min-width: 40px;
    min-height: 40px;
    max-height: 60px;
    max-width: 60px;
}

.button-control-panel-small:hover{
    background-color: var(--button-color-hover);
    color: var(--text-color-hover);
}

.button-hardware-command{
    background-color: var(--background-color-secondary);
    color: var(--text-color);
    border-width: 3px;
    border-style: solid;
    border-color: var(--button-color-primary);
    border-radius: 8px;
    padding: 10px 20px;
    text-align: center;
    text-decoration: none;
    display: inline-block;
    font-size: 1rem;
    margin: 8px 4px;
    transition-duration: 0.2s;
    cursor: pointer;
}

.button-hardware-command:hover{
    background-color: var(--button-color-hover);
    color: var(--text-color-hover);
}

.button-hardware-warning{
  border-color: var(--background-color-warning);
}

}


/* MOBILE SCREENS */
@media only screen and (max-width: 992px){

  /* No slider on mobile screens, just buttons to change freq*/
.hardware-control-slider{
  display: none;
}

.control-toggle-container{
  width: 2em;
  height: 1em;
}

.control-toggle-label-before{
  font-size: 1em;
  width: 8ch;
  padding-right: 0.5em;
  text-align: right;
}

.control-toggle-label-after{
  font-size: 1em;
  width: 8ch;
  padding-left: 0.5em;
  text-align: left;
}

#toggle-pulse-button{
  width: 2em;
  height:1em;
}

#toggle-start-button{
  width: 2em;
  height:1em;
}

.button-control-panel{
    background-color: var(--background-color-secondary);
    color: var(--text-color);
    border-width: 1px;
    border-style: solid;
    border-color: var(--button-color-secondary);
    border-radius: 4px;
    text-align: center;
    text-decoration: none;
    display: inline-block;
    font-size: 1rem;
    margin: 4px 4px;
    padding: 0px 0px;
    transition-duration: 0.2s;
    cursor: pointer;
    width: 60px;
    height: 60px;
    min-width: 40px;
    min-height: 40px;
    max-height: 60px;
    max-width: 60px;
}

.button-control-panel:hover{
    background-color: var(--button-color-hover);
    color: var(--text-color-hover);
}

.button-control-panel-small{
    background-color: var(--background-color-secondary);
    color: var(--text-color);
    border-width: 1px;
    border-style: solid;
    border-color: var(--button-color-secondary);
    border-radius: 4px;
    text-align: center;
    text-decoration: none;
    display: inline-block;
    font-size: 1rem;
    margin: 4px 4px;
    padding: 0px 0px;
    transition-duration: 0.2s;
    cursor: pointer;
    width: 40px;
    height: 40px;
    min-width: 30px;
    min-height: 30px;
    max-height: 60px;
    max-width: 60px;
}

.button-control-panel-small:hover{
    background-color: var(--button-color-hover);
    color: var(--text-color-hover);
}

.button-hardware-command{
    background-color: var(--background-color-secondary);
    color: var(--text-color);
    border-width: 3px;
    border-style: solid;
    border-color: var(--button-color-primary);
    border-radius: 8px;
    padding: 10px 20px;
    text-align: center;
    text-decoration: none;
    display: inline-block;
    font-size: 1rem;
    margin: 8px 4px;
    transition-duration: 0.2s;
    cursor: pointer;
}

.button-hardware-command:hover{
    background-color: var(--button-color-hover);
    color: var(--text-color-hover);
}

.button-hardware-warning{
  border-color: var(--background-color-warning);
}

}






</style>