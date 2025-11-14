<template>
    <div class='d-flex flex-row'>
        <div class='col-lg-9'>
            <div class="d-flex parent-container">
        
                <img id='data-display-image' src='/images/wind_tunnel_profile.png' alt='wind tunnel in profile'>

                <img class='wind-speed-label' src='/images/speed_symbol_A.svg' alt='wind speed at position A label'>
                <!-- <h5 class='wind-speed-label' id='wind-speed-title-A'>v<sub>A</sub>: {{ getPitot.a.latest }}</h5> -->

                <svg class='svg-data-pointer' xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100">
                    <path
                        fill="black"
                        stroke="black"
                        stroke-width="1"
                        d="M50,20 V90 L45,90 L50,99 L55,90 H50 Z"
                    />
                </svg>

            </div>
        </div>

        <div class='col-lg-3 image-container'>
            <div class="image-wrapper">
                <div>
                    <img id='pitch-background-axes' src='/images/background_axes.png' alt='background axes for pitch rotation'>
                    <img :style="'rotate: z ' + getPitch + 'deg;'" class='overlay' id='wind-turbine-pitch-display' src='/images/blade_profile_transparent_small.png' alt='image of wind turbine to display pitch'>
                </div>
            </div>

            <div class='image-buffer'>
                <p>Hidden</p>
            </div>

            <div class="image-wrapper">
                <div>
                    <img id='yaw-background-axes' src='/images/background_axes.png' alt='background axes for yaw rotation'>
                    <img :style="'rotate: z ' + (getYaw - 16)*0.625 + 'deg;'" class='overlay' id='wind-turbine-yaw-display' src='/images/yaw_profile_transparent_small.png' alt='image of wind turbine to display yaw'>
                </div>
            </div>
        </div>
       

    </div>

    
</template>

<script>

import { mapActions, mapGetters } from 'vuex';

export default {
  name: 'DataDisplay',
  components: {
    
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
            'getYaw'
        ]),
        setTopProperty(){
            this.$nextTick(() => {
            if(document.getElementById('pitch-background-axes')){
                console.log('top: ' + (document.getElementById('pitch-background-axes').width) + 'px;')
                return 'top: ' + (document.getElementById('pitch-background-axes').width) + 'px;'
            } else{
                console.log('eh')
                return 'top: 0;'
            }
            });
            
            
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
}

.wind-speed-label{
    position: absolute;
    width: 5%;
    top: 0%;
    left: 50%;
}

.svg-data-pointer{
    position: absolute;
    width: 40%;
    height: 50%;
    top: 0%;
    left: 33%;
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
