<template>

<div v-if='getSessionExpired' class='row'>
  <div class='col-12'>
        <img id='session-end-image' src='https://app.practable.io/ed0/static/images/common/thank-you-screen.svg' alt='session ended'>
    </div>
</div>
<div v-else>
  <div class='row'>
      <div class='col-12'>
        <canvas class="video-canvas" :id="id"></canvas>
      </div>
    </div>
    
    <div class="d-flex flex-row toolbar-bottom"> 
          <toolbar :parentCanvasID="id" parentComponentName="webcam" :parentDivID='id' :showDownload='true' :showPopupHelp='false' :showOptions="false"></toolbar>
          <popup-help v-if="getVideoBURLObtained" class="ms-2" id="popup-help-video-element">
                  <template v-slot:header>
                      <h5> Video streams</h5>
                  </template>
                  <template v-slot:body>
                      Two video streams are available for this experiment. Swap between them with the A and B buttons in the bottom right of this component.

                  </template>
              </popup-help>


          <button v-if="getVideoBURLObtained" type='button' class='button-toolbar button-secondary ms-auto me-2' id='toggle-video-stream-previous-button' aria-label='toggle video previous stream' @click="setSelectedVideoStream('A')">
              A
          </button>

          <button v-if="getVideoBURLObtained" type='button' class='button-toolbar button-secondary me-2' id='toggle-video-stream-next-button' aria-label='toggle video next stream' @click="setSelectedVideoStream('B')">
              B
          </button>
    </div> 
      
</div>    
    
</template>

<script>
import { mapActions } from "vuex";
import { mapGetters } from 'vuex';
import Toolbar from './elements/Toolbar.vue';
import PopupHelp from "./elements/PopupHelp.vue";

export default {
  name: "VideoElement",
  props: ["url", "id"],
  data(){
        return{
          
        }
    },
    components:{
      Toolbar,
      PopupHelp
    },
    computed:{
      ...mapGetters([
        'getSessionExpired',
        'getVideoBURLObtained'
      ]),
    },
  mounted() {
   
  },
  watch:{
     
    },
  methods:{
    ...mapActions([
      'setSelectedVideoStream'
    ]),
  }
};


</script>

<style>
    .video-canvas {
      width: 100%;
      /* height: 100%; */
    }

    #session-end-image {
      width: 100%;
      /* height: 100%; */
    }
</style>