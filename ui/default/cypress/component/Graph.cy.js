import Graph from '@/components/Graph.vue'
import { createStore } from 'vuex'
import commandStore from '@/modules/commandStore.js';
import loggingStore from '@/modules/logging.js';
import dataStore from '@/modules/dataStore.js';
import uiStore from '@/modules/uiStore.js';
import streamStore from '@/modules/streamStore.js';


const createVuexStore = () => 

    createStore({
        modules:{
            commands: commandStore,
            logging: loggingStore,
            data: dataStore,
            ui: uiStore,
            stream: streamStore,
        }
    });

describe('<Graph />', () => {
  it('renders', () => {
      // just runs the mount command within beforeEach
      const store = createVuexStore();
      cy.mount(Graph, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          cy.viewport(1000, 1000)
        })
    })

    it('changing x axis parameter updates selected parameter', () => {
      // just runs the mount command within beforeEach
      const store = createVuexStore();
      cy.mount(Graph, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          cy.viewport(1000, 1000)
          cy.get('#graph-x-axis-select').click();
          cy.get('#graph-x-selection-yaw').click();
          cy.wrap(component).its('selected_x_parameter').should('equal', 'yaw')
        })
    })

     it('changing y axis parameter updates selected parameter', () => {
      // just runs the mount command within beforeEach
      const store = createVuexStore();
      cy.mount(Graph, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          cy.viewport(1000, 1000)
          cy.get('#graph-y-axis-select').click();
          cy.get('#graph-y-selection-pitot').click();
          cy.wrap(component).its('selected_y_parameter').should('equal', 'pitot')
        })
    })

    it('changing y axis parameter updates selected parameter', () => {
      // just runs the mount command within beforeEach
      const store = createVuexStore();
      cy.mount(Graph, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          cy.viewport(1000, 1000)
          cy.get('#graph-y-axis-select').click();
          cy.get('#graph-y-selection-pitot').click();
          cy.wrap(component).its('selected_y_parameter').should('equal', 'pitot')
        })
    })

    

    it('data plots: VISIBLY CHECK RESULT', () => {
      // just runs the mount command within beforeEach
      const store = createVuexStore();
      cy.mount(Graph, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          cy.viewport(1000, 1000);
          //add some new data
          component.$store.dispatch('addData', {
                set: 0,
                time: 1, 
                pitch: 2, 
                pitchDeg: 3,
                yaw: 4, 
                yawDeg: 5,
                speed: 6, 
                fanRPM: 7,
                turbineRPM: 8,
                voltage: 9,
                pitot: 10});

          component.$store.dispatch('addData', {
                set: 0,
                time: 10, 
                pitch: 20, 
                pitchDeg: 30,
                yaw: 40, 
                yawDeg: 50,
                speed: 60, 
                fanRPM: 70,
                turbineRPM: 80,
                voltage: 90,
                pitot: 100});

        })
    })

     it('plotting and then changing axis updates plot: VISIBLY CHECK RESULT', () => {
      // just runs the mount command within beforeEach
      const store = createVuexStore();
      cy.mount(Graph, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          cy.viewport(1000, 1000);
          //add some new data
          component.$store.dispatch('addData', {
                set: 0,
                time: 1, 
                pitch: 2, 
                pitchDeg: 3,
                yaw: 4, 
                yawDeg: 5,
                speed: 6, 
                fanRPM: 7,
                turbineRPM: 8,
                voltage: 9,
                pitot: 10});

          component.$store.dispatch('addData', {
                set: 0,
                time: 10, 
                pitch: 20, 
                pitchDeg: 30,
                yaw: 40, 
                yawDeg: 50,
                speed: 60, 
                fanRPM: 70,
                turbineRPM: 80,
                voltage: 90,
                pitot: 100});

          cy.get('#graph-x-axis-select').click();
          cy.get('#graph-x-selection-speed').click();
          cy.wrap(component).its('selected_x_parameter').should('equal', 'speed')

          cy.get('#graph-y-axis-select').click();
          cy.get('#graph-y-selection-turbineRPM').click();
          cy.wrap(component).its('selected_y_parameter').should('equal', 'turbineRPM')

        })
    })
})