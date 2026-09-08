
<template>

    <nav :class="getDarkTheme ? 'navbar navbar-dark fixed-top navbar-expand-lg navbar-background' : 'navbar navbar-light fixed-top navbar-expand-lg  navbar-background'" id='navbar'>
    <div class="container-fluid">
      <div class="navbar-brand">
          <img src="/images/practable-icon.png" width="30" height="30" alt="practable.io logo">
          Wind Turbine
      </div>
      <button class="navbar-toggler" type="button" data-bs-toggle="collapse" data-bs-target="#navbarSupportedContent" aria-controls="navbarSupportedContent" aria-expanded="false" aria-label="Toggle navigation">
      <span class="navbar-toggler-icon"></span>
      </button>

      <div class="collapse navbar-collapse" id="navbarSupportedContent">
          <ul class="navbar-nav me-auto">

            <!-- <li class="nav-item dropdown">
                  <a class="nav-link dropdown-toggle" href="#" id="toolsdropdown" role="button" data-bs-toggle="dropdown" aria-expanded="false">
                   Tools
                  </a>
                  <ul class="dropdown-menu" aria-labelledby="navbarDropdown2">
                    <li><a class="dropdown-item" id='rulermenu' href="#" @click='addTool("ruler")'>Ruler</a></li>
                    <li><a class="dropdown-item" id='protractormenu' href="#" @click='addTool("protractor")'>Protractor</a></li>
                  </ul>
              </li> -->

              <!-- <li class="nav-item" id="clearworkspace">
                  <a class="nav-link" href="#" tabindex="-1" @click='clearWorkspace'>Clear Workspace</a>
              </li> -->
             
                <li class="nav-item">
                    <clock class='nav-link' />
                </li>

          </ul>

            <ul class="navbar-nav dropstart">

              <li class="nav-item">
                <popup-help class="me-2" id="popup-help-nav-bar">
                  <template v-slot:header>
                      <h5> Interface help ({{ getUIVersion }})</h5>
                  </template>
                  <template v-slot:body>
                      <b>Layout</b><br>
                      You can update the horizontal size of components by clicking and dragging the small icon (diagonal lines in Chrome) in the bottom right corner of a
                      component. You can change the height of components in a row by clicking the same icon at the bottom of a row at the far right of the screen.
                      <br>
                      <b>Zoom</b><br>
                      If the components feel too cramped you can resize them as described above, or you can zoom in/out your browser window by holding Ctrl and pressing
                       + or - (or changing zoom from the settings in your browser).
                       <br>
                       <b>Fan control</b><br>
                       Note that on first starting the fan you may notice a slight delay as, in order to reduce power consumption, the fan motor is powered down 
                       if it receives no commands within a 2 hour period.
                       <br>
                       <b>Graph</b><br>
                       A graphing component is available by scrolling down the page. You can select any recorded variables to plot and this will happen automatically 
                       when snapshots are taken with the Record Snapshot button in the data component.

                  </template>
              </popup-help>
              </li>
  
                <li class="nav-item me-1">
                  <button type='button' class='button-toolbar button-secondary' id='toggle-theme-button' aria-label='toggle dark theme' @click='toggleTheme' :disabled="disableThemeButton">
                      <svg xmlns="http://www.w3.org/2000/svg" width="16" height="16" fill="currentColor" class="bi bi-circle-half" viewBox="0 0 16 16">
                        <path d="M8 15A7 7 0 1 0 8 1zm0 1A8 8 0 1 1 8 0a8 8 0 0 1 0 16"/>
                    </svg>
                  </button>
              </li>

            </ul>

      </div>
    </div>
  </nav>

</template>

<script>

import Clock from "./Clock.vue";
import PopupHelp from "./elements/PopupHelp.vue";
import { mapGetters } from 'vuex';

export default {

  name: 'NavigationBar',
  emits:['toggleworkspace', 'addruler', 'addprotractor', 'clearworkspace'],
  data () {
    return {
      disableThemeButton: false,
    }
  },
  components: {
    Clock,
    PopupHelp
  },
  computed:{
      ...mapGetters([
        'getDarkTheme',
        'getIsChatOn',
        'getUIVersion'
      ])
  },
  methods: {
      addTool(tool){
          this.toggleComponent('workspace');
          setTimeout(() => {this.$emit('add' + tool)}, 100);  //give the workspace time to initialise and then send tool event
          
      },
      toggleComponent(component){
          this.$emit('toggle' + component);
      },
      clearWorkspace(){
          this.$emit('clearworkspace');
      },
      // needs a short delay before can be rerun so as to enable the chart to recolour everything
      toggleTheme(){
          this.disableThemeButton = true;
          setTimeout(() => {
            this.disableThemeButton = false
          }, 1000);
          document.body.classList.toggle("dark-theme");
          this.$store.dispatch('setDarkTheme', document.body.classList.contains("dark-theme"));
      }
  }
}
</script>

<style scoped>


</style>