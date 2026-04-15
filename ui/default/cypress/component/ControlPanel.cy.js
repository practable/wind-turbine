import ControlPanel from '@/components/ControlPanel.vue'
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

describe('<ControlPanel />', () => {
  // beforeEach(() => {
  //   let wrapper = cy.mount(ControlPanel, { 
  //     global: {
  //       plugins: [store]
  //     } })
  // })
  it('renders', () => {
    // just runs the mount command within beforeEach
    const store = createVuexStore();
    cy.mount(ControlPanel, { 
      global: {
        plugins: [store]
      } })
  })

  it('updates fan speed', () => {
      const store = createVuexStore();
      cy.mount(ControlPanel, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          let initialValue = component.$store.getters.getSpeedMin;
          cy.spy(component.$store, 'dispatch').as('dispatchSpy');
          cy.wrap(component).its('getSpeed').should('eq', initialValue)
          cy.get('#speed-step-positive-10').click();
          cy.get('@dispatchSpy').should('have.been.called');
          cy.get('#speed-step-positive-10').click();
          cy.get('@dispatchSpy').should('have.been.called');
          cy.wrap(component).its('getSpeed').should('eq', initialValue + 4)
        })
  })

  it('big increase and one small decreases results in fan value 24', () => {
      const store = createVuexStore();
      cy.mount(ControlPanel, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          let initialValue = component.$store.getters.getSpeedMin;
          cy.spy(component.$store, 'dispatch').as('dispatchSpy');
          cy.wrap(component).its('getSpeed').should('eq', initialValue)
          cy.get('#speed-step-positive-10').click();
          cy.get('@dispatchSpy').should('have.been.called');
          cy.get('#speed-step-negative-1').click();
          cy.get('@dispatchSpy').should('have.been.called');
          cy.wrap(component).its('getSpeed').should('eq', initialValue + 1)
        })
  })

   it('big increase and two small decreases brings back to original fan value', () => {
      const store = createVuexStore();
      cy.mount(ControlPanel, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          let initialValue = component.$store.getters.getSpeedMin;
          cy.spy(component.$store, 'dispatch').as('dispatchSpy');
          cy.wrap(component).its('getSpeed').should('eq', initialValue)
          cy.get('#speed-step-positive-10').click();
          cy.get('@dispatchSpy').should('have.been.called');
          cy.get('#speed-step-negative-1').click();
          cy.get('@dispatchSpy').should('have.been.called');
          cy.get('#speed-step-negative-1').click();
          cy.get('@dispatchSpy').should('have.been.called');
          cy.wrap(component).its('getSpeed').should('eq', initialValue)
        })
  })

  it('fan cannot be set above max value', () => {
      const store = createVuexStore();
      cy.mount(ControlPanel, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          let maxValue = component.$store.getters.getSpeedMax;
          
          for(let i=0; i<20; i++){
            //more than enough clicks to set to above 100%
            cy.get('#speed-step-positive-10').click();
          }
          
          cy.wrap(component).its('getSpeed').should('eq', maxValue)
        })
  })

  it('pitch cannot be set above 100%', () => {
      const store = createVuexStore();
      cy.mount(ControlPanel, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          let maxValue = component.$store.getters.getPitchMax;
          
          for(let i=0; i<20; i++){
            //more than enough clicks to set to above 100%
            cy.get('#pitch-step-positive-10').click();
          }
          
          cy.wrap(component).its('getPitch').should('eq', maxValue)
        })
  })

  it('yaw cannot be set above 100%', () => {
      const store = createVuexStore();
      cy.mount(ControlPanel, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          let maxValue = component.$store.getters.getYawMax;
          
          for(let i=0; i<20; i++){
            //more than enough clicks to set to above 100%
            cy.get('#yaw-step-positive-10').click();
          }
          
          cy.wrap(component).its('getYaw').should('eq', maxValue)
        })
  })

  it('stop button sets fan speed to min value', () => {
      const store = createVuexStore();
      cy.mount(ControlPanel, { 
        global: {
          plugins: [store]
        } }).then(({ component }) => {
          let initialValue = component.$store.getters.getSpeedMin;
          for(let i=0; i<4; i++){
            //more than enough clicks to set to above 100%
            cy.get('#speed-step-positive-10').click();
          }
          cy.get('#stop-command-button').click();
          
          cy.wrap(component).its('getSpeed').should('eq', initialValue)
        })
  })


})