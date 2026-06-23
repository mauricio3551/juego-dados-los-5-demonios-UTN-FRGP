#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

#include <string>

using namespace std;

void actualizarEstadisticas(bool esVictoria, int invocacionesUsadas, string jugador, string &mejorJugador, int &mejorPartida, int estadisticas[3]);
void estadisticasJugadores(string mejorJugador, int mejorPartida, int estadisticas[3]);

#endif //ESTADISTICAS_H
