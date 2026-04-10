//vue3 update
//vastly streamlined

<template>
<div class="m-2 practable-component" id='motor-snapshot-div'>
    <div class="row justify-content-center align-items-center" >

        <table class="table">
            <thead>
                <tr>
                    <th v-for='heading in headings' :key="heading" scope="col">{{heading}}</th>
                </tr>
            </thead>

            <tbody>
                <tr v-for="row in snaps" :id="row.time" :key="row.time">
                    <td v-for='key in Object.keys(row)' :key="key">{{row[key]}}</td>
                </tr>

                <tr>
                    <td class='current'>{{getSecondsSinceStart.toFixed(0)}}</td>
                    <td class='current'>{{getReportedPitch.toFixed(0)}}</td>
                    <td class='current'>{{getReportedYaw.toFixed(0)}}</td>
                    <td class='current'>{{getReportedSpeed.toFixed(0)}}</td>
                    <td class='current'>{{getPitot.a.latest != null ? getPitot.a.latest.toFixed(1) : ''}}</td>
                    <td class='current'>{{getVoltage.toFixed(2)}}</td>
                    <td class='current'>{{getFanRPM.toFixed(0)}}</td>
                    <td class='current'>{{getTurbineRPM.toFixed(0)}}</td>
                </tr>
            </tbody>
                            
        </table> 

	</div>


    <div class='d-grid gap-2 d-sm-block'>
        <button id="record-snapshot-button" type='button' class="button-xsm button-primary" @click="takeSnapshot">Record Snapshot</button>
        <button id="reset-snapshot-button" type='button' class="button-xsm button-warning" @click="toggleResetModal">Reset</button>
        <button id="download-snapshot-button" type='button' class="button-xsm button-secondary" @click="outputToCSV">Download Snapshots</button>
    </div>
    
    <div class="d-flex flex-row">
        <popup-help id="popup-help-snapshot">
            <template v-slot:header>
                <h5> Snapshot tool </h5>
            </template>
            <template v-slot:body>
                <div class='row mb-2'>
                    <div class='col'>
                        <p> Click 'Record Snapshot' to save the current state to the snapshot table. Every time you click a new data set will be added. Click 'Download Snapshots'
                            to download all the snapshots as a .csv file.
                        </p>
                    </div>
                </div>

            </template>
        </popup-help>
    </div>
    

    <div v-if='showResetConfirmModal' class="modal modal-show" tabindex="-1" role="dialog">
        <div class="modal-dialog modal-dialog-centered modal-dialog-scrollable" role="document">
          <div class="modal-content">
            <div class="modal-header">
              <h5 class="modal-title">Reset Data</h5>
              <button type="button" class="btn btn-close" data-bs-dismiss="modal" aria-label="Close" @click='toggleResetModal'>
                
              </button>
            </div>
            <div class="modal-body">
              <p>Are you sure you want to Reset? This will clear all stored data.</p>
            </div>
            <div class="modal-footer">
              <button type="button" class="button-xsm button-danger" @click="resetSnaps(); toggleResetModal();">Reset</button>
              <button type="button" class="button-xsm button-secondary" data-dismiss="modal" data-bs-dismiss="modal" @click="toggleResetModal">Cancel</button>
            </div>
          </div>
        </div>
      </div>

</div>
</template>

<script>
import { mapGetters } from 'vuex';
import PopupHelp from './elements/PopupHelp.vue';

export default {
    name: 'Snapshot',
    props:[
      'headings'
    ],
    components:{
        PopupHelp,
    },
    data(){
        return{
            snaps: [],
            showResetConfirmModal: false,
        }
    },
    computed:{
        ...mapGetters([
            'getCurrentTime',
            'getSecondsSinceStart',
            'getIsRecording',
            'getDarkTheme',
            'getReportedPitch',
            'getReportedYaw',
            'getReportedSpeed',
            'getPitot',
            'getVoltage',
            'getFanRPM',
            'getTurbineRPM'
            
        ]),
    },
    methods: {
        takeSnapshot(){
            
            let new_snap = {
                time: (this.getSecondsSinceStart).toFixed(0), 
                pitch: (this.getReportedPitch).toFixed(0), 
                yaw: (this.getReportedYaw).toFixed(0), 
                speed: (this.getReportedSpeed).toFixed(0), 
                pitot: (this.getPitot.a.latest).toFixed(1), 
                voltage: (this.getVoltage).toFixed(2), 
                fanRPM: (this.getFanRPM).toFixed(0), 
                turbineRPM: (this.getTurbineRPM).toFixed(0)};
                
            this.snaps.push(new_snap);
            
        },
        resetSnaps(){
            this.snaps = [];
        },
        toggleResetModal(){
            this.showResetConfirmModal = !this.showResetConfirmModal;
        },
        outputToCSV(){
          let csv = '';
          let filename = '';
            let date = new Date();
            filename = 'WindTurbine_' + date.getDate().toString() + (date.getMonth() + 1).toString() + date.getFullYear().toString();
          
              //csv = 'Time/s,pitch/deg,yaw/deg,speed[rpm],pitot[m/s],voltage[V]\n';
              csv = 'Timestamp[s],Pitch[raw],Yaw[raw],Fan[raw],AirSpeed[m/s],ε[V],Fan[RPM],Turbine[RPM]\n';
            
            this.snaps.forEach(function(d){
                csv += d.time.toString();
                csv += ",";
                csv += d.pitch.toString();
                csv += ',';
                csv += d.yaw.toString();
                csv += ',';
                csv += d.speed.toString();
                csv += ',';
                csv += d.pitot.toString();
                csv += ',';
                csv += d.voltage.toString();
                csv += ',';
                csv += d.fanRPM.toString();
                csv += ',';
                csv += d.turbineRPM.toString();
                
                csv += "\n";
            });
            filename += '.csv';
          
          let hiddenElement = document.createElement('a');
          hiddenElement.href = 'data:text/csv;charset=utf-8,' + encodeURI(csv);
          hiddenElement.target = '_blank';
          hiddenElement.download = filename;
          hiddenElement.click();
      },
      },
      
}
</script>

<style scoped>

.current{
    border-top: 1px solid var(--background-color-inverted);
    border-bottom: 1px solid var(--background-color-inverted);
    color: green
}

.h-divider{
 margin-top:5px;
 margin-bottom:5px;
 height:1px;
 width:100%;
 border-top:1px solid gray;
}

.v-divider{
 margin-left:5px;
 margin-right:5px;
 padding: 0px;
 width:1px;
 height:100%;
 border-right:1px solid gray;
}

.modal-show{
    display: block;
}
</style>
