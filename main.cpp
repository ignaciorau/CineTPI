#include<iostream>
#include <cstdio>
#include <cstring>
#include "ArchivoPelicula.h"
#include "ArchivoSala.h"
#include "ArchivoFuncion.h"
#include "ArchivoVenta.h"
#include "Funciones.h"
#include "Informes.h"
#include <ctime>
#include <cstdlib>
using namespace std;

int main() {
    srand(time(NULL));
    ArchivoPelicula arcPeli("peliculas.dat");
    ArchivoVenta arcVentas("ventas.dat");
    ArchivoSala arcSala("salas.dat");
    ArchivoFuncion arcFuncion("funciones.dat");
    int opc;
    do {
        system("cls");
        cout << "           MENU PRINCIPAL         " << endl;
        cout << "--------------------------------" << endl;
        cout << "1 - PELICULAS" << endl;
        cout << "2 - SALAS" << endl;
        cout << "3 - FUNCIONES" << endl;
        cout << "4 - VENTAS" << endl;
        cout << "5 - LISTADOS" << endl;
        cout << "6 - CONSULTAS" << endl;
        cout << "7 - INFORMES" << endl;
        cout << "8 - CONFIGURACION" << endl;
        cout << "--------------------------------" << endl;
        cout << "0 - SALIR" << endl;
        cout << "Opcion: ";
        opc = leerEntero();
        switch (opc) {
            case 1:
                menuPeliculas(arcPeli, arcFuncion);
             break;
            case 2:
                menuSalas(arcSala, arcFuncion);
            break;
            case 3:
                menuFunciones(arcFuncion, arcPeli, arcSala);
            break;
            case 4:
            menuVentas(arcPeli, arcFuncion, arcVentas, arcSala);
            break;
            case 5:
                menuListados(arcPeli, arcSala, arcFuncion, arcVentas);
                break;
            case 6:
                menuConsultas(arcPeli, arcFuncion, arcVentas);
                break;
            case 7:
                menuInformes(arcPeli, arcSala, arcFuncion, arcVentas);
                break;
            case 8:
                menuConfiguraciones();
                break;
            case 0:
                system("cls");
                cout << "SALIENDO . . . " <<endl;
                system("pause");
                break;
            default:
                cout << "Opcion invalida." << endl;
                break;
        }
    } while (opc != 0);
    return 0;
}
