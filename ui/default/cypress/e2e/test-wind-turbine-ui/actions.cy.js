/*
In general the approach is:
1. Visit a web page.
2. Query for an element.
3. Interact with that element.
4. Assert about the content on the page.
*/

/// <reference types="cypress" />

context('Actions', () => {
  beforeEach(() => {
    cy.visit('http://localhost:5173/')
  })

  it('Check page loads via the existence of the nav bar title', () => {
    cy.contains('Wind Turbine');
  })

  // https://on.cypress.io/interacting-with-elements

  it('Set a speed and then click on the stop button', () => {
    cy.get('#speed-slider').invoke('val', 30).trigger('input');
    cy.get('#speed-slider').should('have.value', '30');
    cy.contains('Stop').click();
    cy.get('#speed-slider').should('have.value', '23');
  })

  it('Set pitch and check that it updates the diagram correctly', () => {
    cy.get('#pitch-slider').invoke('val', 26).trigger('input');
    cy.get('#pitch-slider').should('have.value', '26');
    cy.contains('Stop').click();
    //stop should not change the pitch slider
    cy.get('#pitch-slider').should('have.value', '26');
    //should update the pitch value in data display
    cy.get('#pitch-label').contains('90 deg')
  })

  it('Set yaw and check that it updates the diagram correctly', () => {
    cy.get('#yaw-slider').invoke('val', 70).trigger('input');
    cy.get('#yaw-slider').should('have.value', '70');
    cy.contains('Stop').click();
    //stop should not change the yaw slider
    cy.get('#yaw-label').contains('45 deg')
  
  })

  it('Record snapshot adds a new line to table', () => {
    //should have the current live data only
    cy.get('.table').find('tbody').find('tr').should('have.length', 1)
    cy.get('#record-snapshot-button').click();
    cy.get('#record-snapshot-button').click();
    cy.get('#record-snapshot-button').click();
    cy.get('.table').find('tbody').find('tr').should('have.length', 4)
  })

  it('Reset does not initially delete all data, but showns confirmation, then data deleted after confirmation clicked', () => {
    //should have the current live data only
    cy.get('.table').find('tbody').find('tr').should('have.length', 1);
    cy.get('#record-snapshot-button').click();
    cy.get('#record-snapshot-button').click();
    cy.get('#record-snapshot-button').click();
    cy.get('.table').find('tbody').find('tr').should('have.length', 4);
    cy.get('#reset-snapshot-button').click();
    cy.get('.table').find('tbody').find('tr').should('have.length', 4);
    cy.get('.modal-header').contains('Reset Data');
    cy.get('.modal-footer').get('.button-danger').click();
    //should now reset all data
    cy.get('.table').find('tbody').find('tr').should('have.length', 1);
  })

  it('Reset does not initially delete all data, but showns confirmation, which when closed rather than reset does not clear data', () => {
    //should have the current live data only
    cy.get('.table').find('tbody').find('tr').should('have.length', 1);
    cy.get('#record-snapshot-button').click();
    cy.get('#record-snapshot-button').click();
    cy.get('#record-snapshot-button').click();
    cy.get('.table').find('tbody').find('tr').should('have.length', 4);
    cy.get('#reset-snapshot-button').click();
    cy.get('.table').find('tbody').find('tr').should('have.length', 4);
    cy.get('.modal-header').contains('Reset Data');
    cy.get('.modal-header').get('.btn-close').click();
    //modal should disappear
    cy.get('.modal-header').should('not.exist');
    //data should not be deleted, so table should still have same length
    cy.get('.table').find('tbody').find('tr').should('have.length', 4);
  })

  it('Download snapshots downloads a file', () => {
    cy.get('.table').find('tbody').find('tr').should('have.length', 1);
    cy.get('#record-snapshot-button').click();
    cy.get('#record-snapshot-button').click();
    cy.get('#record-snapshot-button').click();
    cy.get('.table').find('tbody').find('tr').should('have.length', 4);
    cy.get('#download-snapshot-button').click();
    let date = new Date();
    let filename = 'WindTurbine_' + date.getDate().toString() + (date.getMonth() + 1).toString() + date.getFullYear().toString();
    filename += '.csv';
    cy.readFile(`cypress/downloads/${filename}`);
  })


})
