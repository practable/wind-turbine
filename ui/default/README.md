# wind turbine default user interface


## Testing

Cypress is used for end-to-end testing of the app. While vitest has been used previously for unit testing, this will transition to cypress as well in the future.

### Running tests

To run existing tests first start the locahost version of the app (in a separate terminal):

```
cd wind-turbine/ui/default
npm run dev
```

Then start cypress with:

```
npx cypress open
```

this will open an interface where you can select the type of test to run and the browser you want to run in for testing.

### Writing tests

For end-to-end testing, tests are written in `cypress/e2e/test-wind-turbine-ui/`. See existing test files for examples or the Cypress documentation on E2E testing [here](https://docs.cypress.io/app/get-started/why-cypress#End-to-end-Testing) 

## Project setup
```
npm install
```

### Compiles and hot-reloads for development
```
npm run dev
```

### Compiles and minifies for production
```
npm run build
```

### Lints and fixes files
```
npm run lint
```

