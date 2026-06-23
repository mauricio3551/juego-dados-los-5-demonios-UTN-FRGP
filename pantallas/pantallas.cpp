#include "pantallas.h"
#include <iostream>
#include <limits>

using namespace std;

void pantallaTitulo() {
    cout << R"(

  _      ___  ____      ____ ___ _   _  ____ ___     ____  _____ __  __  ___  _   _ ___ ___  ____
 | |    / _ \/ ___|    / ___|_ _| \ | |/ ___/ _ \   |  _ \| ____|  \/  |/ _ \| \ | |_ _/ _ \/ ___|
 | |   | | | \___ \   | |    | ||  \| | |  | | | |  | | | |  _| | |\/| | | | |  \| || | | | \___ \
 | |___| |_| |___) |  | |___ | || |\  | |__| |_| |  | |_| | |___| |  | | |_| | |\  || | |_| |___) |
 |______\___/|____/    \____|___|_| \_|\____\___/   |____/|_____|_|  |_|\___/|_| \_|___\___/|____/

 +------------------------------+
 |                              |
 |  1 - Jugar                   |
 |  2 - Estadisticas            |
 |  3 - Creditos                |
 |  0 - Salir                   |
 |                              |
 +------------------------------+

)";
}

void pantallaInicioTurno(string jugador, int tiradas, int demonios[5], const string nombres[5], const string sombras[5]) {
    cout << R"(
LOS CINCO DEMONIOS
------------------------------------------------------------
)";

    cout << "Invocacion " << (15 - tiradas + 1) << " de 15 "
         << "(quedan " << tiradas - 1 << " tiradas)" << endl << endl;

    cout << "DESCENDIENTE: " << jugador << endl;

    cout << "ESTADO DE LOS SIGILOS:" << endl;

    for (int i = 0; i < 5; i++) {
        if (demonios[i] == 1) {
            cout << "[ LIBRE ] ";
        } else {
            cout << "[SELLADO] ";
        }

        cout << nombres[i] << " - " << sombras[i] << endl;
    }

    cout << "------------------------------------------------------------" << endl;
}

void imprimirDado(int valor) {
    const string caras[6] = {
        // Dado 1
        "+-------+\n"
        "|       |\n"
        "|   o   |\n"
        "|       |\n"
        "+-------+",

        // Dado 2
        "+-------+\n"
        "| o     |\n"
        "|       |\n"
        "|     o |\n"
        "+-------+",

        // Dado 3
        "+-------+\n"
        "| o     |\n"
        "|   o   |\n"
        "|     o |\n"
        "+-------+",

        // Dado 4
        "+-------+\n"
        "| o   o |\n"
        "|       |\n"
        "| o   o |\n"
        "+-------+",

        // Dado 5
        "+-------+\n"
        "| o   o |\n"
        "|   o   |\n"
        "| o   o |\n"
        "+-------+",

        // Dado 6
        "+-------+\n"
        "| o   o |\n"
        "| o   o |\n"
        "| o   o |\n"
        "+-------+"
    };

    cout << caras[valor - 1] << endl;
}

void pantallaIntroduccion(string &jugador) {
    cout << "" << endl;
    cout << "-----------------------------------------------------------------------------------" << endl;
    cout << "Otonio de 2026. La biblioteca de tu familia fue profanada." << endl;
    cout << "El necronomicon... fue abierto. Cinco sigilos brillan en rojo." << endl;
    cout << "Las sombras vagan por el mundo... Y solo vos podes sellarlas." << endl;
    cout << "Tenes 15 invocaciones antes del amanecer. Sellalas o afronta las consecuencias..." << endl;
    cout << "-----------------------------------------------------------------------------------" << endl;
    cout << "" << endl;

    cout << "Ingrese nombre del descendiente: " << endl;
    cin >> jugador;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void pantallaVictoria(const string jugador, const int tiradas) {
    cout << "" << endl;
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    cout << "AMANECE. El RITUAL FINALIZO EXITOSAMENTE" << endl;
    cout << "" << endl;
    cout << "Los cinco sigilos se apagaron uno tras otro..." << endl;
    cout << "El Necronomicon se cerro por si mismo con un fuerte golpe y volvio a sellarse." << endl;
    cout << jugador << " sobrevivio a la noche mas larga de su vida" << endl;
    cout << "Los antiguos no regresaran... por ahora" << endl;
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    cout << "" << endl;
    cout << "FIN DE LA PARTIDA - VICTORIA" << endl;
    cout << "Sellaste a los 5 demonios" << endl;
    cout << "Invocaciones utilizadas: " << 15 - tiradas << " de 15" << endl;
}

void pantallaDerrota(const string jugador, const int demonios[5], const string nombres[5], const string sombras[5], const int tiradas) {
    cout << "" << endl;
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    cout << "AMANECE Y LOS SIGILOS SIGUEN BRILLANDO..." << endl;
    cout << "" << endl;
    cout << jugador << " no logro completar el ritual a tiempo..." << endl;
    cout << "Las sombras restantes lo arrastraron entre las paginas del Necronomicon" << endl;
    cout << "donde ahora custiodiara el libro hasta que otro descendiente" << endl;
    cout << "repita el ritual, mientras, el mundo se ira consumiendo en la oscuridad..." << endl;
    cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    cout << "" << endl;

    cout << "FIN DE LA PARTIDA - DERROTA" << endl;
    cout << "Demonios sellados: " << endl;
    for (int i = 0; i < 5; i++) {
        if (demonios[i] == 0) {
            cout << "  - " << nombres[i] << " - " << sombras[i] << endl;
        }
    }

    cout << "Demonios libres: ";
    for (int i = 0; i < 5; i++) {
        if (demonios[i] == 1) {
            cout << "  - " << nombres[i] << " - " << sombras[i] << endl;
        }
    }
    cout << "Invocaciones utilizadas: " << 15 - tiradas << " de 15" << endl;
}

void creditosDesarrolladores() {
    cout << "+--------------------------------------------------------------+" << endl;
    cout << " Desarrollares de Los 5 demonios                                " << endl;
    cout << "                                                                " << endl;
    cout << " Equipo 14:                                                     " << endl;
    cout << " Mauricio Gutierrez                       Legajo: 34486         " << endl;
    cout << "                                                                " << endl;
    cout << "+--------------------------------------------------------------+" << endl;
}

void limpiarPantalla() {
    cout << "Presiona Enter para continuar..." << endl;
    cin.get();

    for (int i = 0; i < 100; ++i) {
        cout << endl;
    }
}
