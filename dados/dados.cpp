#include "dados.h"
#include "../pantallas/pantallas.h"
#include <iostream>
#include <cstdlib>

using namespace std;

void tiradaDadosJugador(int dados[3]) {
    dados[0] = rand() % 6 + 1;
    dados[1] = rand() % 6 + 1;

    cout << "Dado 1: " << endl;
    imprimirDado(dados[0]);
    cout << endl;
    cout << "Dado 2: " << endl;
    imprimirDado(dados[1]);
    cout << endl;
}

void tiradaDadosLazamanus(int dados[3]) {
    dados[0] = rand() % 6 + 1;
    dados[1] = rand() % 6 + 1;
    dados[2] = rand() % 6 + 1;

    cout << "Dado 1: " << endl;
    imprimirDado(dados[0]);
    cout << endl;
    cout << "Dado 2: " << endl;
    imprimirDado(dados[1]);
    cout << endl;
    cout << "Dado 3: " << endl;
    imprimirDado(dados[2]);
    cout << endl;
}
