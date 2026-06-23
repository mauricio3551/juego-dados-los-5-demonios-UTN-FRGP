#include "estadisticas.h"
#include <iostream>

using namespace std;

void actualizarEstadisticas(bool esVictoria, int invocacionesUsadas, string jugador, string &mejorJugador, int &mejorPartida, int estadisticas[3]) {
    estadisticas[0]++;

    if (esVictoria) {
        estadisticas[1]++;

        if (invocacionesUsadas < mejorPartida) {
            mejorPartida = invocacionesUsadas;
            mejorJugador = jugador;
        }
    } else {
        estadisticas[2]++;
    }
}

void estadisticasJugadores(string mejorJugador, int mejorPartida, int estadisticas[3]) {
    cout << "" << endl;
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    cout << mejorJugador <<" fue quien sello a los 5 demonios mas rapidamente con " << mejorPartida << " invocaciones." << endl;
    cout << "" << endl;
    cout << "TOTAL DE PARTIDAS: " << estadisticas[0] << endl;
    cout << "VICTORIAS: " << estadisticas[1] << endl;
    cout << "DERROTAS: " << estadisticas[2] << endl;
    cout << "" << endl;
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
}
