<template>

<div v-if='getSessionExpired' class='session-end-root'>
  <div class="media-frame">
    <div class='media-inner'>
        <img id='session-end-image' src='https://app.practable.io/ed0/static/images/common/thank-you-screen.svg' alt='session ended'>
    </div>
  </div>
  
</div>
<div v-else class="video-element-root">
  <div class='media-frame'>
      <div class='media-inner'>
        <canvas class="video-canvas" :id="id"></canvas>
      </div>
    </div>


    <div class="d-flex flex-row sticky-wrap">
      <div class="toolbar-bottom"> 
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
    
</div> 







<!-- <div v-if='getSessionExpired' class='row'>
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
      
</div>     -->
    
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

<style scoped>
.video-element-root,
.session-end-root {
  height: 100%;
  min-height: 0;
  display: flex;
  flex-direction: column;
}

.media-frame {
  position: relative;   /* containing block for .media-inner */
  flex: 1 1 auto;
  min-height: 0;
  overflow: hidden;
}

.media-inner {
  position: absolute;
  inset: 0;             /* definite height, no percentage involved */
}

#session-end-image {
  display: block;
  width: 100%;
  height: auto;
  max-width: 100%;
  max-height: 100%;     /* now resolves — .media-inner is definite */
}

.video-canvas {
  position: absolute;
  inset: 0;
  width: 100%;
  height: 100%;
  object-fit: contain;
  object-position: center;
}
 </style>