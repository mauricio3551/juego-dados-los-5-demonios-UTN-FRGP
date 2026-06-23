#include "Main.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include "juego/juego.h"

using namespace std;

int main() {
    srand(time(0));

    string mejorJugador = "NADIE";
    int mejorPartida = 16;
    int estadisticas[3] = {0, 0, 0};

    juego(mejorJugador, mejorPartida, estadisticas);

    return 0;
}
