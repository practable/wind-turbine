//d="M50,20 V90 L45,90 L50,99 L55,90 H50 Z" path for arrow head

<template>
    <div class='d-flex flex-row'>
        <div class='col-lg-9'>
            <div class="d-flex parent-container">
        
                <img id='data-display-image' src='/images/passthrough-profile-v2.png' alt='wind tunnel in profile'>

                <!-- Labels for measured values with an svg pointer to the position that value is measured if necessary-->
                 <!-- Wind speed -->
                 
                <p class='wind-speed-label' id='wind-speed-label-A'>{{ getPitotDisplay }} m/s</p>
                <svg class='svg-data-pointer-wind-speed-A' id='wind-speed-A-label-datapointer' xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100">
                    <path
                        fill="black"
                        stroke="black"
                        stroke-width="1"
                        d="M50,20 V90 L47.5,90 L47.5,95 L52.5,95 L52.5,90 H50 Z"
                    />
                </svg>
                 
                

                <!-- Turbine RPM -->
                <p class='turbine-rpm-label' id='turbine-rpm-label'>{{ getTurbineRPM.toFixed(0) }} rpm</p>
                <svg class='svg-data-pointer-turbine-rpm' id='turbine-rpm-label-datapointer' xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100">
                    <path
                        fill="black"
                        stroke="black"
                        stroke-width="1"
                        d="M50,80 V10 L47.5,10 L47.5,5 L52.5,5 L52.5,10 H50 Z"
                    />
                </svg>

                <!-- Generated Voltage -->
                <p class='generated-voltage-label' id='generated-voltage-label'>{{ getVoltage.toFixed(2) }} V</p>
                <svg class='svg-data-pointer-generated-voltage' id='generated-voltage-label-datapointer' xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100">
                    <path
                        fill="black"
                        stroke="black"
                        stroke-width="1"
                        d="M50,20 V90 L47.5,90 L47.5,95 L52.5,95 L52.5,90 H50 Z"
                    />
                </svg>

                <!-- Fan speed as a percentage -->
                <p class='fan-rpm-label' id='fan-rpm-label'>{{ getReportedSpeedPercentage.toFixed(0) }} %</p>
                <svg class='svg-data-pointer-fan-rpm' id='fan-rpm-label-datapointer' xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100">
                    <path
                        fill="black"
                        stroke="black"
                        stroke-width="1"
                        d="M50,80 V10 L47.5,10 L47.5,5 L52.5,5 L52.5,10 H50 Z"
                    />
                </svg>

            </div>
        </div>

        <div class='col-lg-3 image-container'>
            <div class="image-wrapper">
                <div>
                    <img id='pitch-background-axes' src='/images/background_axes.png' alt='background axes for pitch rotation'>
                    <img :style="'rotate: z ' + getPitchInDeg + 'deg;'" class='overlay' id='wind-turbine-pitch-display' src='/images/blade-profile-transparent.svg' alt='image of wind turbine to display pitch'>
                    <p class='pitch-label' id='pitch-label'>{{ getPitchInDeg.toFixed(0) }} deg</p>
                </div>
            </div>

            <div class='image-wrapper'>
                <!-- <p>Hidden</p> -->
                 <div>
                    <img id='wind-direction-image' src='/images/wind-direction.svg' alt='direction of wind relative to pitch and yaw'>
                 </div>
                 
            </div>

            <div class="image-wrapper">
                <div>
                    <img id='yaw-background-axes' src='/images/background_axes.png' alt='background axes for yaw rotation'>
                    <img :style="'rotate: z ' + -1*getYawInDeg + 'deg;'" class='overlay' id='wind-turbine-yaw-display' src='/images/turbine-top-view-colour-transparent.svg' alt='image of wind turbine to display yaw'>
                    <p class='yaw-label' id='yaw-label'>{{ getYawInDeg.toFixed(0) }} deg</p>
                </div>
            </div>

            <div class="d-flex flex-row align-items-start justify-content-end mt-4">
                <popup-help class="" id="popup-help-data-display">
                    <template v-slot:header>
                        <h5> Data Display </h5>
                    </template>
                    <template v-slot:body>
                        This component presents a live feed of the data received from the hardware as well as the approximate set position of the blade pitch and turbine yaw in degrees.
                        The following data is available:<br>
                        - Wind speed in the test section in m/s<br>
                        - Generated voltage in V<br>
                        - Turbine rotational speed in revolutions per minute (RPM)<br>
                        - Fan speed (wind driver) as a percentage of full fan speed.<br>
                        - Pitch angle as an approximate angle in degrees for the outer blade tip measured relative to the wind direction.<br>
                        - Yaw angle as an approximate angle in degrees measured relative to the wind direction. <br>

                    </template>
                </popup-help>
            </div>
        </div>
    </div>

    

    
</template>

<script>

import { mapActions, mapGetters } from 'vuex';
import PopupHelp from './elements/PopupHelp.vue';

export default {
  name: 'DataDisplay',
  components: {
    PopupHelp
  },
  props: {
    
  },
  data () {
        return {
           
        }
    },
    mounted(){
      
    },
  computed:{
        ...mapGetters([
            'getPitot',
            'getPitch',
            'getYaw',
            'getTurbineRPM',
            'getVoltage',
            'getFanRPM',
            'getPitchInDeg',
            'getYawInDeg',
            'getReportedSpeedPercentage'
        ]),
        getPitotDisplay(){
            try{
                let val = this.getPitot.a.latest.toFixed(1);
                return val;
            } catch{
                return this.getPitot.a.latest;
            }
        }
        
    },
    watch:{
       
    },
    methods:{
        ...mapActions([
          
        ]),
        
        
      }
  }
</script>

<!-- Add "scoped" attribute to limit CSS to this component only -->
<style scoped>
.parent-container{
    position: relative;
    top: 0;
    left: 0;
}

#data-display-image{
    width: 100%;
    position: relative;
    top: 0;
    left: 0;
    padding-top: 3%;
    padding-bottom: 3%;
}

.wind-speed-label{
    position: absolute;
    font-size: 1em;
    width: 20%;
    top: 0%;
    left: 23%;
    border-style: solid;
    border-color: var(--background-color-inverted);
    border-radius: 4px;
    padding: 2px;
}

.svg-data-pointer-wind-speed-A{
    position: absolute;
    width: 40%;
    height: 60%;
    top: -5%;
    left: 20%;
}

.turbine-rpm-label{
    position: absolute;
    font-size: 1em;
    width: 20%;
    top: 90%;
    left: 35%;
    border-style: solid;
    border-color: var(--background-color-inverted);
    border-radius: 4px;
    padding: 2px;
}

.svg-data-pointer-turbine-rpm{
    position: absolute;
    width: 40%;
    height: 55%;
    top: 47%;
    left: 31%;
}

.generated-voltage-label{
    position: absolute;
    font-size: 1em;
    width: 20%;
    top: 0%;
    left: 53%;
    border-style: solid;
    border-color: var(--background-color-inverted);
    border-radius: 4px;
    padding: 2px;
}

.svg-data-pointer-generated-voltage{
    position: absolute;
    width: 40%;
    height: 60%;
    top: -5%;
    left: 38%;
}

.fan-rpm-label{
    position: absolute;
    font-size: 1em;
    width: 20%;
    top: 90%;
    left: 70%;
    border-style: solid;
    border-color: var(--background-color-inverted);
    border-radius: 4px;
    padding: 2px;
}

.svg-data-pointer-fan-rpm{
    position: absolute;
    width: 40%;
    height: 55%;
    top: 47%;
    left: 65%;
}

.pitch-label{
    position: absolute;
    font-size: 1em;
    width: 30%;
    top: 40%;
    left: 60%;
    border-style: solid;
    border-color: var(--background-color-inverted);
    border-radius: 4px;
    padding: 2px;
}

.yaw-label{
    position: absolute;
    font-size: 1em;
    width: 30%;
    top: 40%;
    left: 60%;
    border-style: solid;
    border-color: var(--background-color-inverted);
    border-radius: 4px;
    padding: 2px;
}

.image-container {
  height: var(--row-one-height);
  margin-top: 0px;
}

.image-wrapper {
  height: auto;
  margin-top: 20px;
  flex-grow: 1;
}

.image-wrapper div {
  position: relative;
  display: flex;
  align-items: left;
  justify-content: left;
  width: 100%;
}

.image-wrapper img {
  width: 50%;
  max-height: 100%;
}

.image-wrapper .overlay {
  position: absolute;
  width: 50%;
  top: 0;
  left: 0;
}

.image-buffer{
    position: relative;
    display: flex;
    height: 40px;
}

.image-buffer p{
    display: none;
}

</style>
