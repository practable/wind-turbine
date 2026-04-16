import ControlPanel from '@/components/ControlPanel.vue'
import { createStore } from 'vuex'
import commandStore from '@/modules/commandStore.js';
import loggingStore from '@/modules/logging.js';
import dataStore from '@/modules/dataStore.js';
import uiStore from '@/modules/uiStore.js';
import streamStore from '@/modules/streamStore.js';

import { Server } from 'mock-socket';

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

  it('updating pitch does not activate speed function but a websocket send is still called', () => {
        const store = createVuexStore();
        
        cy.mount(ControlPanel, { 
          global: {
            plugins: [store]
          } }).then(({ component }) => {
            //create a mock websocket that will not actually need to respond to anything or form a connection
            component.$store.dispatch('setDataSocket', new WebSocket('ws://localhost:3000'));
            //setup spys for the correct function and for datasocket
            cy.spy(component, 'sendCommandUpdateSpeed').as('speedSpy');
            cy.spy(component.$store.getters.getDataSocket, 'send').as('dataSocketSpy');
            //click PITCH BUTTON
            cy.get('#pitch-step-positive-10').click();
            //check that the speed function is not called and datasocket is called
            cy.get('@speedSpy').should('not.have.been.called');
            cy.get('@dataSocketSpy').should('have.been.called');
  
            component.$store.getters.getDataSocket.close()
            //component.$store.dispatch('setDataSocket', '');
          })
    })
    
    it('updating speed activates correct function and a websocket send is called', () => {
        const store = createVuexStore();
        //
        cy.mount(ControlPanel, { 
          global: {
            plugins: [store]
          } }).then(({ component }) => {
            //create a mock websocket that will not actually need to respond to anything or form a connection
            component.$store.dispatch('setDataSocket', new WebSocket('ws://localhost:3000'));
            //setup spys for the correct function and for datasocket
            cy.spy(component, 'sendCommandUpdateSpeed').as('speedSpy');
            cy.spy(component.$store.getters.getDataSocket, 'send').as('dataSocketSpy');
            //click on appropriate button
            cy.get('#speed-step-positive-10').click();
            //check that both the function and datasocket are called
            cy.get('@speedSpy').should('have.been.called');
            cy.get('@dataSocketSpy').should('have.been.called');
  
            cy.get('@dataSocketSpy').should( a => { 
              const spy = a["getCalls"](); 
              expect(spy[0].args[0]).to.eq('{"set":"fan","to":25}')
            })
  
            component.$store.getters.getDataSocket.close()
          })
    })
  
    it('updating pitch sends correct command', () => {
        const store = createVuexStore();
        //
        cy.mount(ControlPanel, { 
          global: {
            plugins: [store]
          } }).then(({ component }) => {
            //create a mock websocket that will not actually need to respond to anything or form a connection
            component.$store.dispatch('setDataSocket', new WebSocket('ws://localhost:3000'));
            //setup spys for the correct function and for datasocket
            cy.spy(component, 'sendCommandUpdatePitch').as('pitchSpy');
            cy.spy(component.$store.getters.getDataSocket, 'send').as('dataSocketSpy');
            //click on appropriate button
            cy.get('#pitch-step-positive-10').click();
            //check that both the function and datasocket are called
            cy.get('@pitchSpy').should('have.been.called');
            cy.get('@dataSocketSpy').should('have.been.called');
  
            cy.get('@dataSocketSpy').should( a => { 
              const spy = a["getCalls"](); 
              expect(spy[0].args[0]).to.eq('{"set":"pitch","to":3}')
            })
  
            component.$store.getters.getDataSocket.close()
          })
    })
  
    it('updating yaw sends correct command', () => {
        const store = createVuexStore();
        //
        cy.mount(ControlPanel, { 
          global: {
            plugins: [store]
          } }).then(({ component }) => {
            //create a mock websocket that will not actually need to respond to anything or form a connection
            component.$store.dispatch('setDataSocket', new WebSocket('ws://localhost:3000'));
            //setup spys for the correct function and for datasocket
            cy.spy(component, 'sendCommandUpdateYaw').as('yawSpy');
            cy.spy(component.$store.getters.getDataSocket, 'send').as('dataSocketSpy');
            //click on appropriate button
            cy.get('#yaw-step-positive-10').click();
            //check that both the function and datasocket are called
            cy.get('@yawSpy').should('have.been.called');
        
            cy.get('@dataSocketSpy').should( a => { 
              const spy = a["getCalls"](); 
              expect(spy[0].args[0]).to.eq('{"set":"yaw","to":10}')
            })
  
            component.$store.getters.getDataSocket.close()
          })
    })

  


})