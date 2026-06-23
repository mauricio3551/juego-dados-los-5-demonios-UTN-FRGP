#ifndef JUEGO_H
#define JUEGO_H

#include <string>

using namespace std;

void juego(string &mejorJugador, int &mejorPartida, int estadisticas[3]);
bool cargarDemoniosParaSellar(const int demonios[5], int demoniosParaSellar[5], const int dados[3]);
void tiradaExitosa(int &tiradas, int dados[3], int demonios[5], const int demoniosParaSellar[5], const string nombres[5], const string sombras[5], const string condicionSellado[5]);
void tiradaFallida(int &tiradas);
void comprobarCondicionVictoria(int demonios[5], bool &esVictoria);
void lazamanusTiraDados(int &tiradas, const int demonios[5], bool hayDemoniosParaSellar, bool esVictoria, int dados[3]);

#endif //JUEGO_H
