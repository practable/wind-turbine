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
	beforeUnmount() { 
      this.destroyPlayer();
	  this.destroyPlayerB();
	  document.removeEventListener("streams:dropped", this.reconnect);
    },
	mounted(){
		// var _this = this;
		// var reconnect = function () {
		// 	_this.accessVideo();
		// 	_this.accessVideoB();
		// };
		//make second and subsequent connections
		document.addEventListener("streams:dropped", this.reconnect);
	},
	methods:{
		reconnect(){
			this.accessVideo();
			this.accessVideoB();
		},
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
		// createPlayer(url){
		// 	let canvas = document.getElementById('video-element-A');
    	// 	this.player = new JSMpeg.Player(url, {canvas: canvas, preserveDrawingBuffer: true});
		// },
		createPlayer(url) {
			this.destroyPlayer();
			let canvas = document.getElementById('video-element-A');
			if (!canvas || !url) return;

			this.player = new JSMpeg.Player(this.url, {
			canvas: canvas, 
			preserveDrawingBuffer: true
			});
      	},
		createPlayerB(url) {
			this.destroyPlayerB();
			let canvas = document.getElementById('video-element-B');
			if (!canvas || !url) return;

			this.playerB = new JSMpeg.Player(this.urlB, {
			canvas: canvas, 
			preserveDrawingBuffer: true
			});
      	},
		destroyPlayer() {
			if (!this.player) return;
			try {
				this.player.destroy();
			} catch (e) {
				console.warn('player destroy failed', e);
			}
			this.player = null;
		},
		destroyPlayerB() {
			if (!this.playerB) return;
			try {
				this.playerB.destroy();
			} catch (e) {
				console.warn('player destroy failed', e);
			}
			this.playerB = null;
		},
		// createPlayerB(url){
		// 	let canvas = document.getElementById('video-element-B');
    	// 	this.playerB = new JSMpeg.Player(url, {canvas: canvas, preserveDrawingBuffer: true});
		// }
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
        url:{
           immediate: true,
            handler(newUrl, oldUrl) {
              if (newUrl === oldUrl) return;
              this.destroyPlayer();
              if (!newUrl) return;            
              this.createPlayer(newUrl);
            }
         },
        urlB:{
           immediate: true,
            handler(newUrl, oldUrl) {
              if (newUrl === oldUrl) return;
              this.destroyPlayerB();
              if (!newUrl) return;                      
              this.createPlayerB(newUrl);
            }
         }
	}
}


</script>

<style scoped>
/* #video-canvas{
	width:80%;
	height: 100%;
} */
</style>