<template>
    <div class='d-flex flex-row align-items-top justify-content-center'>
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

        <div class='col-lg-3'>
            <div class='axes-container'>
                    <div class='image-axes-container-one'>
                        <img class='background-axes-one' id='pitch-background-axes' src='/images/background_axes.png' alt='background axes for pitch rotation'>
                        <img :style="'rotate: z ' + getPitch + 'deg;'" class='wind-turbine-pitch' id='wind-turbine-pitch-display' src='/images/blade_profile_transparent_small.png' alt='image of wind turbine to display pitch'>
                    </div>
         
                
          
                    <div class='image-axes-container-two'>
                        <img :style="setTopProperty" class='background-axes-two' id='yaw-background-axes' src='/images/background_axes.png' alt='background axes for yaw rotation'>
                        <img :style="'rotate: z ' + (getYaw - 16)*0.625 + 'deg;'" class='wind-turbine-yaw' id='wind-turbine-yaw-display' src='/images/yaw_profile_transparent_small.png' alt='image of wind turbine to display yaw'>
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
        // getPitch(val){
        //     let img = document.getElementById('wind-')
        // }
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

.axes-container{
    position: relative;
    display: flex;
    flex-direction: column;
}

.image-axes-container-one{
    position: relative;
    height: calc(var(--row-one-height)/2)
    /* margin: 10px;
    padding: 10px; */
    /* display: flex;
    height: 50%; */
    /* display: flex;
    top: 0;
    left: 0; */
}

.image-axes-container-two{
    position: relative;
    height: calc(var(--row-one-height)/2)
    /* margin: 10px;
    padding: 10px; */
    /* display: flex;
    height: 50%; */
    /* display: flex;
    flex: 0%;
    top: 0;
    left: 0; */
}

.background-axes-one{
    position: absolute;
    width: 60%;
    /* height: 60%; */
    top: 0;
    left: 0;
    
}

.background-axes-two{
    position: absolute;
    width: 60%;
    /* height: 60%; */
    /* top: 100%; */
    top: 0;
    left: 0;
    
}

.wind-turbine-pitch{
    position: absolute;
    width: 60%;
    /* height: 60%; */
    top: 0;
    left: 0;
    /* rotate: z 0deg; */
}

.wind-turbine-yaw{
    position: absolute;
    width: 60%;
    /* height: 60%; */
    /* top: 100%; */
    top: 0;
    left: 0;
    /* rotate: z 0deg; */
}

</style>
