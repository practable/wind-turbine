const picoStore = {

    state: () => ({
        picoSocket: null,
    }),

    mutations: {
        SET_PICO_SOCKET(state, socket){
            state.picoSocket = socket;
        },
    },
    actions: {
        setPicoSocket(context, socket){
            context.commit('SET_PICO_SOCKET', socket);
        },
    },
    getters: {
        getPicoSocket(state){
            return state.picoSocket;
        },
    }
}

export default picoStore;