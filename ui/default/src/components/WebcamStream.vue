<template>

</template>

<script>
import axios from "axios";
import JSMpeg from "@cycjimmy/jsmpeg-player";
import { mapGetters } from "vuex";

export default {
	name: "WebcamStream",
	components:{
		
	},
    data(){
        return{
			stream: Object,
			player: null,
			playerB: null
        }
    },
    computed:{
		...mapGetters([
			'isMobile',
			'getDataSocket'
		]),
		streamOK(){			
			return this.$store.getters.getStream("video");
		},
		streamBOK(){			
			return this.$store.getters.getStream("video-b");
		},
		url(){
			return this.$store.getters.getVideoURL;
		},
		urlB(){
			return this.$store.getters.getVideoBURL;
		},
	},
	created(){
		
	},
	mounted(){
		var _this = this;
		var reconnect = function () {
			_this.accessVideo();
			_this.accessVideoB();
		};
		//make second and subsequent connections
		document.addEventListener("streams:dropped", reconnect);
	},
	methods:{
		accessVideo(){
			this.stream = this.$store.getters.getStream("video");
				var accessURL = this.stream.url;
				var token = this.stream.token;
				var store = this.$store;
				store.dispatch("deleteVideoURL");		////THIS HAS BEEN ADDED
				axios
				.post(accessURL, {}, { headers: { Authorization: token } })
				.then((response) => {
					store.dispatch("setVideoURL", response.data.uri);
				})
				.catch((err) => console.log(err));
		},
		accessVideoB(){
			this.stream = this.$store.getters.getStream("video-b");
			//video-b may not exist if this is a setup with only one video feed
			if(this.stream.url){
				var accessURL = this.stream.url;
				var token = this.stream.token;
				var store = this.$store;
				store.dispatch("deleteVideoBURL");		////THIS HAS BEEN ADDED
				axios
				.post(accessURL, {}, { headers: { Authorization: token } })
				.then((response) => {
					store.dispatch("setVideoBURL", response.data.uri);
				})
				.catch((err) => console.log(err));
			} else{
				console.log('no video-b stream available')
			}
				
		},
		createPlayer(url){
			let canvas = document.getElementById('video-element-A');
    		this.player = new JSMpeg.Player(url, {canvas: canvas, preserveDrawingBuffer: true});
		},
		createPlayerB(url){
			let canvas = document.getElementById('video-element-B');
    		this.playerB = new JSMpeg.Player(url, {canvas: canvas, preserveDrawingBuffer: true});
		}
	},
	watch:{
		streamOK: function(is) {
			if (is) {
				this.accessVideo();
			} else{
				console.log("no stream");
			}
    	},
		streamBOK: function(is) {
			if (is) {
				this.accessVideoB();
			} else{
				console.log("no stream B");
			}
		},
		url(url){
			//create player once when the url is obtained
			this.createPlayer(url);
		},
		urlB(url){
			//create player once when the url is obtained
			this.createPlayerB(url);
		},
		// isMobile(){
		// 	//when the screen size changes between mobile and not, the video elements are destroyed and recreated resulting in
		// 	//the JSMPEG player not showing. By destroying the player it will trigger a reconnect event that will reconnect video and data streams.
		// 	//any existing datasocket will be closed during the connect() function in ControlPanel
		// 	if(this.player && !this.player.beingDestroyed){
		// 		//if a player is in the process of being destroyed then do not attempt to destroy it again if isMobile updates again in the mean time
		// 		this.player.beingDestroyed = true;
		// 		this.player.destroy();
		// 	}
		// 	if(this.playerB && !this.playerB.beingDestroyed){
		// 		this.playerB.beingDestroyed = true;
		// 		this.playerB.destroy();
		// 	}
			
			
		// }
	}
}


</script>

<style scoped>
/* #video-canvas{
	width:80%;
	height: 100%;
} */
</style>