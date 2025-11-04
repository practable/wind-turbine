<template>
    <div class="d-flex align-items-center justify-content-center">

        <img id='data-display-image' src='/images/wind_tunnel_profile.png' alt='wind tunnel in profile'>
        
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
            
        ]),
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
#data-display-image{
    width: 100%;
}
</style>
