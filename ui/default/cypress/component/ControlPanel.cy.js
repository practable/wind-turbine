import ControlPanel from '@/components/ControlPanel.vue'
import store from '@/store'

describe('<ControlPanel />', () => {
  beforeEach(() => {
    cy.mount(ControlPanel, { 
      global: {
        plugins: [store]
      } })
  })
  it('renders', () => {
    // just runs the mount command within beforeEach
    
  })

  // it('large fan speed increase changes fan.set appropriately', () => {
  //   expect(store.getters.getSpeed).to.eq(23)
  //   cy.get('#speed-step-positive-10').click();
  //   cy.get('#speed-step-positive-10').click();
  //   cy.wait(500)
  //   console.log(store.getters.getSpeed)
  //   expect(store.getters.getSpeed).to.eq(26)
  // })

})