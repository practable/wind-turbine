<template>

	<div class="container-fluid practable-component webcam-stream" id="video">
    	<div class="feed-pane" v-show="getSelectedVideoStream == 'A'">
			<video-element id="video-element-A" />
		</div>
		<div class="feed-pane" v-show="getSelectedVideoStream == 'B'">
			<video-element id="video-element-B" />
		</div>
  	</div>

<!-- <div class='container-fluid m-2 practable-component'>
<div class='row' id="video">
	
	<div v-show="getSelectedVideoStream == 'A'" class='col-12'>
		<video-element id="video-element-A" />
	</div>
	<div v-show="getSelectedVideoStream == 'B'" class='col-12'>
		<video-element id="video-element-B" />
	</div>

	
</div>
</div> -->
</template>

<script>
import { mapGetters } from "vuex";
import VideoElement from "./VideoElement.vue";

export default {
	name: "WebcamDisplay",
	components:{
		VideoElement,
	},
    data(){
        return{
			stream: Object,
        }
    },
    computed:{
		...mapGetters([
			'getSelectedVideoStream',
			'getVideoBURLObtained'
		]),
	},
	created(){
		
	},
	mounted(){
		//console.log(this.getVideoBURLObtained)
	},
	methods:{
		
	},
	watch:{
		
	}
}


</script>

<style scoped>
.webcam-stream {
  display: flex;
  flex-direction: column;
  min-height: 0;
  padding: 0.5rem;
}

.feed-pane {
  flex: 1 1 auto;
  min-height: 0;
  display: flex;            /* so the child's flex:1 1 auto works */
  flex-direction: column;
}

.webcam-stream :deep(.video-element-root),
.webcam-stream :deep(.session-end-root) {
  flex: 1 1 auto;
  min-height: 0;
}
</style>