#ifndef PANTALLAS_H
#define PANTALLAS_H

#include <string>

using namespace std;

void pantallaTitulo();
void pantallaInicioTurno(string jugador, int tiradas, int demonios[5], const string nombres[5], const string sombras[5]);
void imprimirDado(int valor);
void pantallaIntroduccion(string &jugador);
void pantallaVictoria(string jugador, int tiradas);
void pantallaDerrota(string jugador, const int demonios[5], const string nombres[5], const string sombras[5], int tiradas);
void creditosDesarrolladores();
void limpiarPantalla();

#endif //PANTALLAS_H
