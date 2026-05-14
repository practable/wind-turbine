<template>
<div class='container-fluid m-2 practable-component'>
<div class='row' id="video">
	
	<div v-show="getSelectedVideoStream == 'A'" class='col-12'>
		<video-element id="video-element-A" />
	</div>
	<div v-show="getSelectedVideoStream == 'B'" class='col-12'>
		<video-element id="video-element-B" />
	</div>

	
</div>
</div>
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

</style>