<template>

	<div class="container-fluid practable-component d-flex flex-column h-100 min-h-100">
		
        <!-- Component Header -->
        <!-- <header class="m-2" v-if="false">
            <canvas id="smoothie-chart_angle" width="468" height="80"></canvas>
        </header> -->
		
        <!-- Component Body -->
        <article class="m-0 flex-grow-1">
            <picoscope-view :url="url"/>
        </article>

        <!-- Component Footer -->
        <!-- <footer class="m-0" v-if="false">
            Here comes the footer
        </footer> -->

	</div>
    
</template>

<script>

import axios from "axios";

import PicoscopeView from './PicoscopeView.vue';

export default {

    name: 'PicoscopeStream',

    components: {
        PicoscopeView,
    },

    data() {    
        return {
			stream: Object,
        }
    },
    
    computed: {
        urlOK() {
            return this.$store.getters.getPicoDataURLObtained;
        },

        streamOK() {
            return this.$store.getters.getStream("pico");
        },
        
        url() {
            return this.$store.getters.getPicoDataURL;
        },

    },

    mounted() {
		var _this = this;
		var reconnect = function () {
			console.log("RECONNECT EVENT");
			_this.getWebsocketConnection();
		};
		//make second and subsequent connections
		document.addEventListener("streams:dropped", reconnect);
    },

    methods: {
        getWebsocketConnection() {
			this.stream = this.$store.getters.getStream("pico");
            var accessURL = this.stream.url;
            var token = this.stream.token;
            var store = this.$store;
            store.dispatch("deletePicoDataURL");		//NEWLY ADDED
            axios
                .post(accessURL, {}, { headers: { Authorization: token } })
                .then((response) => {
                    store.dispatch("setPicoDataURL", response.data.uri);
                })
                .catch((err) => console.log(err));
		}
    },

    watch: {
		streamOK: function(is) {
			if (is) {
				this.getWebsocketConnection();
			} else{
				console.log("no stream");
			}
        },
    },
}

</script>

<style scoped>
</style>