#include "juego.h"
#include "../dados/dados.h"
#include "../pantallas/pantallas.h"
#include "../estadisticas/estadisticas.h"
#include <iostream>
#include <string>
#include <limits>

using namespace std;

void juego(string &mejorJugador, int &mejorPartida, int estadisticas[3]) {
    int dados[3];
    string jugador;

    const int CANTIDAD_DEMONIOS = 5;
    const int TIRADAS_INICIALES = 15;

    const int DEMONIO_SELLADO = 0;
    const int DEMONIO_LIBRE = 1;

    const string nombres[CANTIDAD_DEMONIOS] = {
        "Baramos",
        "Dracolord",
        "Darck",
        "WhiteKing",
        "Lazamanus"
    };

    const string sombras[CANTIDAD_DEMONIOS] = {
        "Sombra del Fuego",
        "Sombra del Agua",
        "Sombra de la Tierra",
        "Sombra del Aire",
        "Sombra Mayor"
    };

    const string condicionSellado[CANTIDAD_DEMONIOS] = {
    "Doble",
        "Suma 7",
        "Consecutivos",
        "Suma mayor o igual a 10",
        "Dos 6 o dos 5"
    };

    int opcion;

    do{
      pantallaTitulo();
      cin >> opcion;
      if (cin.fail()) {
          cin.clear();
          opcion = -1;
      }
      cin.ignore(numeric_limits<streamsize>::max(), '\n'); //esto ignora el buffer para no tener problemas con el limpiar pantalla

      //Es un switch para cada opcion del juego. Las llaves {} en el case 1 son para poder inicializar variables dentro
      //Fue la mejor solucion que encontre en internet, pero siento que no es la mas eficaz

      switch (opcion) {
          case 1: {
              int tiradas = TIRADAS_INICIALES;
              int demonios[CANTIDAD_DEMONIOS] = {DEMONIO_LIBRE, DEMONIO_LIBRE, DEMONIO_LIBRE, DEMONIO_LIBRE, DEMONIO_LIBRE};
              int demoniosParaSellar[CANTIDAD_DEMONIOS] = {DEMONIO_SELLADO, DEMONIO_SELLADO, DEMONIO_SELLADO, DEMONIO_SELLADO, DEMONIO_SELLADO};
              bool hayDemoniosParaSellar = false;
              bool esVictoria = false;

              pantallaIntroduccion(jugador);

              do {
                  pantallaInicioTurno(jugador, tiradas, demonios, nombres, sombras);
                  tiradaDadosJugador(dados);

                  cout << "Ahora veremos si puedes sellar a algun demonio..." << endl;
                  limpiarPantalla();

                  for (int i = 0; i < 5; i++) {
                      demoniosParaSellar[i] = 0; //limpia el array de demonios para sellar antes de cada tirada, esto es para saber que demonios se habilitan para ser sellados
                  }
                  hayDemoniosParaSellar = cargarDemoniosParaSellar(demonios, demoniosParaSellar, dados);

                  if (hayDemoniosParaSellar) {
                      tiradaExitosa(tiradas, dados, demonios, demoniosParaSellar, nombres, sombras, condicionSellado);
                  } else {
                      tiradaFallida(tiradas);
                  }

                  comprobarCondicionVictoria(demonios, esVictoria);

                  lazamanusTiraDados(tiradas, demonios, hayDemoniosParaSellar, esVictoria, dados);
              } while (tiradas > 0 && !esVictoria);

              if (esVictoria) {
                  pantallaVictoria(jugador, tiradas);
                  limpiarPantalla();
              } else {
                  pantallaDerrota(jugador, demonios, nombres, sombras, tiradas);
                  limpiarPantalla();
              }

              int invocacionesUsadas = TIRADAS_INICIALES - tiradas;

              actualizarEstadisticas(esVictoria, invocacionesUsadas, jugador, mejorJugador, mejorPartida, estadisticas);

              break;
          }

          case 2:
              estadisticasJugadores(mejorJugador, mejorPartida, estadisticas);
              limpiarPantalla();
              break;

          case 3:
              creditosDesarrolladores();
              limpiarPantalla();
              break;

          case 0: {
              char confirmacionSalida;

              cout << "Seguro que deseas salir? (S/N): ";
              cin >> confirmacionSalida;
              cin.ignore(numeric_limits<streamsize>::max(), '\n');

              if (confirmacionSalida == 'S' || confirmacionSalida == 's') {
                  opcion = 0;
              } else {
                  opcion = -1;
              }

              break;
          }

          default:
              cout << "Opcion incorrecta!" << endl;
              break;
      }



    } while (opcion != 0);
}

bool cargarDemoniosParaSellar(const int demonios[5], int demoniosParaSellar[5], const int dados[3]) {
    const bool sonDobles = dados[0] == dados[1];
    const bool sumaSiete = dados[0] + dados[1] == 7;
    const bool sonConsecutivos = (dados[0] + 1 == dados[1]) || (dados[1] + 1 == dados[0]);
    const bool sumaMayorIgualDiez = dados[0] + dados[1] >= 10;
    const bool igualesSeisOCinco =
        (dados[0] == 6 && dados[1] == 6) ||
        (dados[0] == 5 && dados[1] == 5);
    bool hayDemonioParaSellar = false;

    if (sonDobles && demonios[0] == 1) {
        demoniosParaSellar[0] = 1;
        hayDemonioParaSellar = true;
    }

    if (sumaSiete && demonios[1] == 1) {
        demoniosParaSellar[1] = 1;
        hayDemonioParaSellar = true;
    }

    if (sonConsecutivos && demonios[2] == 1) {
        demoniosParaSellar[2] = 1;
        hayDemonioParaSellar = true;
    }

    if (sumaMayorIgualDiez && demonios[3] == 1) {
        demoniosParaSellar[3] = 1;
        hayDemonioParaSellar = true;
    }

    if (igualesSeisOCinco && demonios[4] == 1) {
        demoniosParaSellar[4] = 1;
        hayDemonioParaSellar = true;
    }

    return hayDemonioParaSellar;
}

void tiradaExitosa(int &tiradas, int dados[3], int demonios[5], const int demoniosParaSellar[5], const string nombres[5], const string sombras[5], const string condicionSellado[5]) {
    int seleccionDemonio;

    cout << "--- INVOCACION " << (15 - tiradas + 1) << " - " << "RESULTADO ---" << endl;
    cout << "Tirada de dados: " << "[" << dados[0] << "] " << "[" << dados[1] << "]" << endl;
    cout << "" << endl;
    cout << "Combinaciones cumplidas: " << endl;

    int posicionRealDemonios[5];
    int cantidadOpciones = 0;

    //lo mas importante del juego, aca verifico que el demonio este libre y que la tirada de dados cumpla para sellarlo
    //lo de la posicion es para que el jugador vea un orden logico de opciones, pero el juego sepa que demonio corresponde a la opcion elegida
    for (int i = 0; i < 5; i++) {
        if (demoniosParaSellar[i] == 1 && demonios[i] == 1) { //verifica que el demonio este libre y que cumpla la condicion para ser sellado
            posicionRealDemonios[cantidadOpciones] = i; //de esta forma sabemos que posicion corresponde a la opcion que se muestra al jugador, ya que no siempre van a ser las mismas
            cout << cantidadOpciones + 1 << " - " << nombres[i] << " - " << condicionSellado[i] << endl;
            cantidadOpciones++;
        }
    }

    do {
        cout << "Que sigilo deseas apagar?... " << endl;
        cin >> seleccionDemonio;
        if (cin.fail()) {
            cin.clear();
            seleccionDemonio = 0;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (seleccionDemonio < 1 || seleccionDemonio > cantidadOpciones) {
            cout << "Opcion incorrecta. Elige uno de los sigilos disponibles" << endl;
        }

    } while (seleccionDemonio < 1 || seleccionDemonio > cantidadOpciones);


    int posicionReal = posicionRealDemonios[seleccionDemonio - 1];
    cout << nombres[posicionReal] << " - " << sombras[posicionReal] << " ha sido SELLADO!!" << endl;
    demonios[posicionReal] = 0;
    tiradas--;
    limpiarPantalla();
}

void tiradaFallida(int &tiradas) {
    cout << "La tirada no cumple ninguna combinacion de los demonios libres..." << endl;
    cout << "La invocacion FALLO!!..." << endl;
    tiradas--;
    cout << "Tiradas restantes: " << tiradas << endl;
    limpiarPantalla();
}

void comprobarCondicionVictoria(int demonios[5], bool &esVictoria) {
    bool todosSellados = true;

    for (int i = 0; i < 5; i++) {
        if (demonios[i] == 1) {
            todosSellados = false;
        }
    }

    if (todosSellados) {
        cout << "FELICIDADES!! HAS SELLADO A LOS 5 DEMONIOS!!" << endl;
        esVictoria = true;
        limpiarPantalla();
    }
}

void lazamanusTiraDados(int &tiradas, const int demonios[5], const bool hayDemoniosParaSellar, const bool esVictoria, int dados[3]) {
    if (demonios[4] == 1 && !hayDemoniosParaSellar && !esVictoria) {
        cout << "Lazamanus sigue libre y tu invocacion fallo, ahora le toca a el tirar 3 dados. Si los 3 caen en 6, es tu fin..." << endl;
        limpiarPantalla();

        tiradaDadosLazamanus(dados);
        cout << "Tirada de dados: " << "[" << dados[0] << "] " << "[" << dados[1] << "] " << "[" << dados[2] << "]" << endl;
        if (dados[0] == 6 && dados[1] == 6 && dados[2] == 6) {
            cout << "Lazamanus ha ganado, tu partida se termina..." << endl;
            tiradas = 0;
            limpiarPantalla();
        } else {
            cout << "Lazamanus no ha podido tirar tres 6, puedes respirar..." << endl;
            limpiarPantalla();
        }
    }
}
