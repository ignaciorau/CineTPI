#include "Funciones.h"
#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "ArchivoPelicula.h"
#include "ArchivoVenta.h"
#include "ArchivoSala.h"
#include "ArchivoFuncion.h"
#include "Genero.h"
#include <ctime>
#include <direct.h> ///este maneja los directorios en windows
using namespace std;

static const char asientos[CAPACIDAD_MAXIMA][3] =
{
    "A1","A2","A3","A4","A5","A6",
    "B1","B2","B3","B4","B5","B6",
    "C1","C2","C3","C4","C5","C6",
    "D1","D2","D3","D4","D5","D6",
    "E1","E2","E3","E4","E5","E6"
};

static float precioPorTipoSala(int idTipo);

void leerTexto(char *destino, int tam)
{
    cin >> ws;
    cin.getline(destino, tam);
    if(cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
    }
}
int leerEntero()
{
    int valor;
    cin >> valor;

    if (cin.eof())
    {
        cin.clear();
        exit(0);
    }

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        valor = -1;
    }

    return valor;
}
float leerReal()
{
    float valor;
    cin >> valor;

    if (cin.eof())
    {
        cin.clear();
        exit(0);
    }

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        valor = -1;
    }

    return valor;
}
bool confirmarVenta(float total)
{
    cout << "\nTotal a pagar: $" << total << endl;
    cout << "Confirma la venta? 1-Si / 0-No: ";
    int confirmar = leerEntero();
    return confirmar == 1;
}
void venderEntradas(ArchivoPelicula &arcPeli, ArchivoVenta &arcVentas, ArchivoFuncion &arcFuncion, ArchivoSala &arcSala)
{
    system("cls");
    cout << "============================================"<<endl;
    cout << "                   VENTAS                   "<<endl;
    cout << "============================================"<<endl;
    cout << "\n--- PELICULAS DISPONIBLES--"<<endl;
    arcPeli.listarTodos();
    cout << "---------------------------" <<endl;
    int idPeli;
    cout << "Ingrese el ID de la pelicula: ";
    idPeli = leerEntero();
    int posPeli=arcPeli.buscarPorID(idPeli);
    if(posPeli==-1)
    {
        cout << "\n[ERROR] No existe una pelicula con ese ID."<<endl;
        system("pause");
        return;
    }
    Pelicula peliElegida=arcPeli.leerRegistro(posPeli);
    if(peliElegida.getEliminado())
    {
        cout << "\n[ERROR] La pelicula seleccionada esta dada de baja."<<endl;
        system("pause");
        return;
    }
    cout << "\n--- FUNCIONES DISPONIBLES ---" << endl;
    arcFuncion.listarPorPelicula(idPeli);
    cout << "-----------------------------" << endl;

    int idFuncion;
    cout << "Ingrese el ID de la funcion: ";
    idFuncion = leerEntero();
    int posFuncion = arcFuncion.buscarPorID(idFuncion);
    if(posFuncion == -1)
    {
        cout << "\n[ERROR] No existe una funcion con ese ID." << endl;
        system("pause");
        return;
    }
    Funcion funcionElegida = arcFuncion.leerRegistro(posFuncion);
    if(funcionElegida.getEliminado() || funcionElegida.getIDPelicula() != idPeli)
    {
        cout << "\n[ERROR] La funcion no corresponde a esa pelicula." << endl;
        system("pause");
        return;
    }

    int posSala = arcSala.buscarPorID(funcionElegida.getIDSala());
    if(posSala == -1)
    {
        cout << "\n[ERROR] No existe la sala de la funcion." << endl;
        system("pause");
        return;
    }
    Sala salaElegida = arcSala.leerRegistro(posSala);
    if(salaElegida.getEliminado())
    {
        cout << "\n[ERROR] La sala de la funcion esta dada de baja." << endl;
        system("pause");
        return;
    }

    int capacidad = salaElegida.getCapacidad();
    if(capacidad < 1 || capacidad > CAPACIDAD_MAXIMA)
    {
        cout << "\n[ERROR] La capacidad de la sala es invalida." << endl;
        system("pause");
        return;
    }

    if(funcionElegida.getAsientosVendidos() >= capacidad)
    {
        cout << "\n[ERROR] La funcion esta completa." << endl;
        system("pause");
        return;
    }

    cout << "\n--- ASIENTOS DISPONIBLES ---" << endl;
    for(int i = 1; i <= capacidad; i++)
    {
        cout << i << ". " << asientos[i - 1];

        if(funcionElegida.getAsientoOcupado(i))
            cout << " (ocupado)";

        cout << endl;
    }

    int numeroAsiento;
    do
    {
        cout << "Seleccione asiento (1-" << capacidad << "): ";
        numeroAsiento = leerEntero();

        if(numeroAsiento < 1 || numeroAsiento > capacidad)
            cout << "[ERROR] Opcion invalida." << endl;
        else if(funcionElegida.getAsientoOcupado(numeroAsiento))
            cout << "[ERROR] Ese asiento ya esta ocupado." << endl;

    }
    while(numeroAsiento < 1 || numeroAsiento > capacidad ||
            funcionElegida.getAsientoOcupado(numeroAsiento));

    char nombreFormato[20];
    strcpy(nombreFormato, nombreTipoSala(salaElegida.getIDTipo()));
    float precioEntrada = precioPorTipoSala(salaElegida.getIDTipo());

    if(precioEntrada == 0)
    {
        cout << "\n[ERROR] Tipo de sala invalido." << endl;
        system("pause");
        return;
    }

    cout << "\nSala: " << salaElegida.getIDSala()
         << " | Tipo: " << nombreFormato
         << " | Entrada: $" << precioEntrada << endl;

    char clienteSocio[50];
    cout << "Nombre del cliente o Nro de Socio: ";
    leerTexto(clienteSocio, 50);

    if(!confirmarVenta(precioEntrada))
    {
        cout << "\nVenta cancelada." << endl;
        system("pause");
        return;
    }

    int nuevoIDVenta = 1;
    FILE *p=fopen("ventas.dat", "rb");
    if(p!=NULL)
    {
        fseek(p,0,SEEK_END);
        nuevoIDVenta= (ftell(p)/sizeof(Venta))+1;
        fclose(p);
    }
    Venta nuevaVenta;
    nuevaVenta.setIDVenta(nuevoIDVenta);
    nuevaVenta.setIDFuncion(idFuncion);
    nuevaVenta.setIDPelicula(peliElegida.getIDPelicula());
    nuevaVenta.setIDSala(salaElegida.getIDSala());
    nuevaVenta.setIDGenero(peliElegida.getIDGenero());
    nuevaVenta.setAsiento(numeroAsiento);
    nuevaVenta.setPrecio(precioEntrada);
    nuevaVenta.setFechaFuncion(funcionElegida.getFechaFuncion());
    nuevaVenta.setEliminado(false);

    if(!arcFuncion.venderAsiento(idFuncion, numeroAsiento, capacidad))
    {
        cout << "\n[ERROR] No se pudo reservar el asiento. Venta cancelada." << endl;
        system("pause");
        return;
    }

    if(!arcVentas.escribirRegistro(nuevaVenta))
    {
        arcFuncion.liberarAsiento(idFuncion, numeroAsiento);
        cout << "\n[AVISO] No se pudo guardar la venta. El asiento quedo libre." << endl;
        system("pause");
        return;
    }

    system("cls");
    cout << "======================================" <<endl;
    cout << "            ENTRADA EMITIDA           " <<endl;
    cout << "======================================" <<endl;
    cout << "Ticket / Venta Nro: #" <<nuevoIDVenta <<endl;
    cout << "Cliente / Socio   : " <<clienteSocio <<endl;
    cout << "Pelicula          : " << peliElegida.getTitulo()<<endl;
    cout << "Formato           : " << nombreFormato<<endl;
    cout << "Funcion           : #" << idFuncion << " - Sala " << funcionElegida.getIDSala() <<endl;
    cout << "Asiento           : " << asientos[numeroAsiento - 1] <<endl;
    cout << "Total             : $" <<precioEntrada <<endl;
    cout << "======================================" <<endl;
    cout << "Venta registrada correctamente en el sistema." <<endl;
    system("pause");
}
void menuVentas(ArchivoPelicula &arcPeli, ArchivoFuncion &arcFuncion, ArchivoVenta &arcVentas, ArchivoSala &arcSala)
{
    int opc;
    do
    {
        system("cls");
        cout << "\n--- MENU VENTAS ---" << endl;
        cout << "1 - VENDER ENTRADA" << endl;
        cout << "2 - ELIMINAR VENTA" << endl;
        cout << "3 - MODIFICAR VENTA" << endl;
        cout << "------------------------------" <<endl;
        cout << "0 - VOLVER" << endl;
        cout << "OPCION: ";
        opc = leerEntero();
        switch (opc)
        {
        case 1:
            venderEntradas(arcPeli, arcVentas, arcFuncion, arcSala);
            break;
        case 2:
        {
            int id;
            cout << "ID de venta a eliminar: ";
            id = leerEntero();
            int pos = arcVentas.buscarPorID(id);
            if (pos == -1)
            {
                cout << "No se encontro la venta." << endl;
            }
            else
            {
                Venta venta = arcVentas.leerRegistro(pos);
                if (venta.getEliminado())
                {
                    cout << "La venta ya estaba eliminada." << endl;
                }
                else if (arcVentas.bajaLogica(id))
                {
                    arcFuncion.liberarAsiento(venta.getIDFuncion(), venta.getAsiento());
                    cout << "Venta eliminada y asiento liberado." << endl;
                }
                else
                {
                    cout << "No se pudo eliminar la venta." << endl;
                }
            }
            system("pause");
            break;
        }
        case 3:
            modificarVenta(arcVentas, arcFuncion, arcSala);
            break;
        case 0:
            break;
        default:
            cout << "Opcion invalida." << endl;
            system("pause");
            break;
        }
    }
    while (opc != 0);
}
void modificarVenta(ArchivoVenta &arcVentas, ArchivoFuncion &arcFuncion, ArchivoSala &arcSala)
{
    system("cls");
    cout << "============================================"<<endl;
    cout << "              MODIFICAR VENTA               "<<endl;
    cout << "============================================"<<endl;

    int idVenta;
    arcVentas.listarTodos();
    cout << endl;
    cout << "ID de venta a modificar (0 - para volver): ";
    idVenta = leerEntero();
    if (idVenta == 0) return;
    int posVenta = arcVentas.buscarPorID(idVenta);
    if(posVenta == -1)
    {
        cout << "\n[ERROR] No existe una venta con ese ID."<<endl;
        system("pause");
        return;
    }

    Venta venta = arcVentas.leerRegistro(posVenta);
    if(venta.getEliminado())
    {
        cout << "\n[ERROR] La venta seleccionada esta dada de baja."<<endl;
        system("pause");
        return;
    }

    int posFuncion = arcFuncion.buscarPorID(venta.getIDFuncion());
    if(posFuncion == -1)
    {
        cout << "\n[ERROR] No existe la funcion de la venta."<<endl;
        system("pause");
        return;
    }
    Funcion funcion = arcFuncion.leerRegistro(posFuncion);
    if(funcion.getEliminado())
    {
        cout << "\n[ERROR] La funcion de la venta esta dada de baja."<<endl;
        system("pause");
        return;
    }

    int posSala = arcSala.buscarPorID(funcion.getIDSala());
    if(posSala == -1)
    {
        cout << "\n[ERROR] No existe la sala de la funcion."<<endl;
        system("pause");
        return;
    }
    Sala sala = arcSala.leerRegistro(posSala);
    if(sala.getEliminado())
    {
        cout << "\n[ERROR] La sala de la funcion esta dada de baja."<<endl;
        system("pause");
        return;
    }

    int capacidad = sala.getCapacidad();
    if(capacidad < 1 || capacidad > CAPACIDAD_MAXIMA)
    {
        cout << "\n[ERROR] La capacidad de la sala es invalida."<<endl;
        system("pause");
        return;
    }

    int asientoActual = venta.getAsiento();
    if(asientoActual < 1 || asientoActual > capacidad)
    {
        cout << "\n[ERROR] El asiento actual de la venta es invalido."<<endl;
        system("pause");
        return;
    }

    cout << "\n--- VENTA ACTUAL ---" << endl;
    venta.mostrar();
    cout << "Asiento actual: " << asientos[asientoActual - 1] << endl;
    cout << "Precio actual: $" << venta.getPrecio() << endl;

    cout << "\n--- ASIENTOS DISPONIBLES ---" << endl;
    for(int i = 1; i <= capacidad; i++)
    {
        cout << i << ". " << asientos[i - 1];

        if(i == asientoActual)
            cout << " (actual)";
        else if(funcion.getAsientoOcupado(i))
            cout << " (ocupado)";

        cout << endl;
    }

    int numeroAsiento;
    do
    {
        cout << "Seleccione el nuevo asiento (1-" << capacidad << "): ";
        numeroAsiento = leerEntero();

        if(numeroAsiento < 1 || numeroAsiento > capacidad)
            cout << "[ERROR] Opcion invalida." << endl;
        else if(numeroAsiento != asientoActual && funcion.getAsientoOcupado(numeroAsiento))
            cout << "[ERROR] Ese asiento ya esta ocupado." << endl;

    }
    while(numeroAsiento < 1 || numeroAsiento > capacidad ||
            (numeroAsiento != asientoActual && funcion.getAsientoOcupado(numeroAsiento)));

    float precio;
    do
    {
        cout << "Nuevo precio (actual $" << venta.getPrecio() << "): ";
        precio = leerReal();

        if(precio <= 0)
            cout << "[ERROR] El precio debe ser mayor a 0." << endl;

    }
    while(precio <= 0);

    cout << "\nConfirma la modificacion? 1-Si / 0-No: ";
    int confirmar = leerEntero();
    if(confirmar != 1)
    {
        cout << "\nModificacion cancelada." << endl;
        system("pause");
        return;
    }

    bool cambioAsiento = numeroAsiento != asientoActual;

    if(cambioAsiento)
    {
        if(!arcFuncion.liberarAsiento(venta.getIDFuncion(), asientoActual))
        {
            cout << "\n[ERROR] No se pudo liberar el asiento actual."<<endl;
            system("pause");
            return;
        }

        if(!arcFuncion.venderAsiento(venta.getIDFuncion(), numeroAsiento, capacidad))
        {
            arcFuncion.venderAsiento(venta.getIDFuncion(), asientoActual, capacidad);
            cout << "\n[ERROR] No se pudo reservar el nuevo asiento."<<endl;
            system("pause");
            return;
        }
    }

    venta.setAsiento(numeroAsiento);
    venta.setPrecio(precio);

    if(!arcVentas.modificarRegistro(venta, posVenta))
    {
        if(cambioAsiento)
        {
            arcFuncion.liberarAsiento(venta.getIDFuncion(), numeroAsiento);
            arcFuncion.venderAsiento(venta.getIDFuncion(), asientoActual, capacidad);
        }
        cout << "\n[ERROR] No se pudo guardar la modificacion."<<endl;
        system("pause");
        return;
    }

    system("cls");
    cout << "======================================" <<endl;
    cout << "            VENTA MODIFICADA          " <<endl;
    cout << "======================================" <<endl;
    venta.mostrar();
    cout << "Asiento             : " << asientos[numeroAsiento - 1] <<endl;
    cout << "Total               : $" << precio <<endl;
    cout << "======================================" <<endl;
    cout << "Venta modificada correctamente en el sistema." <<endl;
    system("pause");
}
static int funcionesActivasPelicula(ArchivoFuncion &arc, int idPeli)
{
    int n=0, total =arc.contarTodos();
    for(int i=0; i<total; i++)
    {
        Funcion f= arc.leerRegistro(i);
        if(!f.getEliminado() && f.getIDPelicula() == idPeli) n++;
    }
    return n;
}

void menuPeliculas(ArchivoPelicula &arcPeli, ArchivoFuncion &arcFuncion)
{
    int opc;
    do
    {
        system("cls");
        cout << "\tMENU PELICULAS" <<endl;
        cout << "------------------------------" << endl;
        cout << "1 - AGREGAR PELICULA" << endl;
        cout << "2 - MODIFICAR PELICULA" << endl;
        cout << "3 - ELIMINAR PELICULA" << endl;
        cout << "------------------------------" <<endl;
        cout << "0 - VOLVER" << endl;
        cout << "OPCION: ";
        opc = leerEntero();
        switch (opc)
        {
        case 1:
            arcPeli.alta();
            system("pause");
            break;
        case 2:
        {
            system("cls");
            arcPeli.listarTodos();
            cout << endl;
            int id;
            cout << "ID a modificar (0 - para volver): ";
            id = leerEntero();
            if (id == 0) return;
            if (arcPeli.modificarPorId(id))
            {
                cout << "Pelicula modificada." << endl;
            }
            else
            {
                cout << "No se encontro el ID." << endl;
            }
            system("pause");
            break;
        }
        case 3:
        {
            int id;
            cout << "ID a dar de baja: ";
            id = leerEntero();
            if (funcionesActivasPelicula(arcFuncion, id) > 0)
            {
                cout << "[ERROR] La pelicula tiene funciones activas. Elimine primero esas funciones." <<endl;
                system ("pause");
            }
            else if (arcPeli.bajaLogica(id))
            {
                cout << "Baja realizada." << endl;
                system("pause");
            }
            else
            {
                cout << "No se encontro el ID." << endl;
                system("pause");
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Opcion invalida." << endl;
            system("pause");
            break;
        }
    }
    while (opc != 0);
}

static int funcionesActivasSala(ArchivoFuncion &arc, int idSala)
{
    int n=0, total=arc.contarTodos();
    for(int i= 0; i<total; i++)
    {
        Funcion f =arc.leerRegistro(i);
        if(!f.getEliminado() && f.getIDSala() == idSala) n++;
    }
    return n;
}

void menuSalas(ArchivoSala &arcSala, ArchivoFuncion &arcFuncion)
{
    int opc;
    do
    {
        system("cls");
        cout << "\tMENU SALAS"<< endl;
        cout << "------------------------------" << endl;
        cout << "1 - AGREGAR SALA" << endl;
        cout << "2 - MODIFICAR SALA" << endl;
        cout << "3 - ELIMINAR SALA" << endl;
        cout << "------------------------------" <<endl;
        cout << "0 - VOLVER" << endl;
        cout << "OPCION: ";
        opc = leerEntero();
        switch (opc)
        {
        case 1:
            arcSala.alta();
            system("pause");
            break;
        case 2:
        {
            system("cls");
            arcSala.listarTodos();
            cout << endl;
            int id;
            cout << "ID a modificar: ";
            id = leerEntero();
            if (arcSala.modificarPorId(id, arcFuncion))
            {
                cout << "Sala modificada." << endl;
            }
            else
            {
                cout << "No se encontro el ID." << endl;
            }
            system("pause");
            break;
        }
        case 3:
        {
            int idSala;
            cout << "ID de sala a borrar: ";
            idSala = leerEntero();
            if (funcionesActivasSala(arcFuncion, idSala)> 0){
                cout << "[ERROR] La sala tiene funciones activas. Elimine primero esas funciones" <<endl;
            } else if (arcSala.bajaLogica(idSala))
            {
                cout << "Baja confirmada de la sala: " << idSala << endl;
            }
            else
            {
                cout << "No se encontro el ID." << endl;
            }
            system("pause");
            break;
        }
        case 0:
            break;
        default:
            cout << "Opcion invalida." << endl;
            system("pause");
            break;
        }
    }
    while (opc != 0);
}

void menuFunciones(ArchivoFuncion &arcFuncion, ArchivoPelicula &arcPeli, ArchivoSala &arcSala)
{
    int opc;
    do
    {
        system("cls");
        cout << "\tMENU FUNCIONES"<<endl;
        cout << "------------------------------" << endl;
        cout << "1 - AGREGAR FUNCION" << endl;
        cout << "2 - MODIFICAR FUNCION" << endl;
        cout << "3 - ELIMINAR FUNCION" << endl;
        cout << "------------------------------" <<endl;
        cout << "0 - VOLVER" << endl;
        cout << "OPCION: ";
        opc = leerEntero();
        switch (opc)
        {
        case 1:
            arcFuncion.alta(arcPeli, arcSala);
            system("pause");
            break;
        case 2:
        {
            system("cls");
            arcFuncion.listarTodos();
            cout << endl;
            int id;
            cout << "ID a modificar (0 - para volver): ";
            id = leerEntero();
            if (id == 0) return;
            if (arcFuncion.modificarPorId(id, arcPeli, arcSala))
            {
                cout << "Funcion modificada." << endl;
            }
            else
            {
                cout << "No se encontro el ID." << endl;
            }
            system("pause");
            break;
        }
        case 3:
        {
            int id;
            cout << "ID a dar de baja: ";
            id = leerEntero();
            if (arcFuncion.bajaLogica(id))
            {
                cout << "Baja realizada." << endl;
                system("pause");
            }
            else
            {
                cout << "No se encontro el ID." << endl;
                system("pause");
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Opcion invalida." << endl;
            system("pause");
            break;
        }
    }
    while (opc != 0);
}
bool copiarBinario(const char* origen, const char* destino)///copia exacta byte x byte (.dat <<->> .bkp)
{
    FILE *pOrigen = fopen(origen, "rb");
    if(pOrigen==nullptr)
    {
        return false;
    }
    FILE *pDestino = fopen(destino, "wb");
    if(pDestino==nullptr)
    {
        fclose(pOrigen);
        return false;
    }
    char buffer[4096];
    size_t bytesLeidos;
    while((bytesLeidos= fread(buffer,1,sizeof(buffer),pOrigen))>0)
    {
        if (fwrite(buffer,1,bytesLeidos,pDestino)!=bytesLeidos)
        {
            fclose(pOrigen);
            fclose(pDestino);
            return false;
        }
    }
    fclose(pOrigen);
    fclose(pDestino);
    return true;
}

bool confirmarAleatorio()
{
    int codigoGenerado = 10000 + rand()% 90000;
    int codigoIngresado;
    cout << "PARA CONTINUAR INGRESE EL SIGUIENTE CODIGO: "<<codigoGenerado<<endl;
    cout << "CODIGO DE CONFIRMACION: ";
    if(!(cin>> codigoIngresado))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    return codigoGenerado==codigoIngresado;
}
void menuCopiaSeguridad()
{
    int opc;
    _mkdir("backups");
    do
    {
        system("cls");
        cout << "REALIZAR COPIA DE SEGURIDAD"<<endl;
        cout << "-----------------------------------"<<endl;
        cout << "1 - PELICULAS"<<endl;
        cout << "2 - SALAS"<<endl;
        cout << "3 - FUNCIONES"<<endl;
        cout << "4 - VENTAS"<<endl;
        cout << "5 - TODOS LOS ARCHIVOS"<<endl;
        cout << "-----------------------------------"<<endl;
        cout << "0 - VOLVER"<<endl;
        cout << "OPCION: ";
        opc = leerEntero();
        switch(opc)
        {
        case 1:
            if(copiarBinario("peliculas.dat","backups/peliculas.bkp"))
            {
                cout << "\nCopia de seguridad de PELICULAS realizada con exito." <<endl;
            }
            else
            {
                cout << "\n[ERROR] No se pudo respaldar peliculas.dat (verifique que exista)." <<endl;
                system("pause");
            }
            break;
        case 2:
            if(copiarBinario("salas.dat", "backups/salas.bkp"))
            {
                cout << "\nCopia de seguridad de SALAS realizada con exito."<<endl;
            }
            else
            {
                cout << "\n[ERROR] No se pudo respaldar salas.dat (verifique que exista)."<<endl;
            }
            system("pause");
            break;
        case 3:
            if(copiarBinario("funciones.dat", "backups/funciones.bkp"))
            {
                cout << "\nCopia de seguridad de FUNCIONES realizada con exito."<<endl;
            }
            else
            {
                cout << "\n[ERROR] No se pudo respaldar funciones.dat (verifique que exista)."<<endl;
            }
            system("pause");
            break;
        case 4:
            if(copiarBinario("ventas.dat", "backups/ventas.bkp"))
            {
                cout << "\nCopia de seguridad de VENTAS realizada con exito."<<endl;
            }
            else
            {
                cout << "\n[ERROR] No se pudo respaldar ventas.dat (verifique que exista)." <<endl;
            }
            system("pause");
            break;
        case 5:
        {
            cout << "\nRealizando copia de seguridad completa. . . "<<endl;
            bool okPeli= copiarBinario("peliculas.dat", "backups/peliculas.bkp");
            bool okSala= copiarBinario("salas.dat", "backups/salas.bkp");
            bool okFunc= copiarBinario("funciones.dat", "backups/funciones.bkp");
            bool okVent= copiarBinario("ventas.dat", "backups/ventas.bkp");

            cout << "- Peliculas: "<< (okPeli ? "OK" : "Sin archivo / Error")<< endl;
            cout << "- Salas    : "<< (okSala ? "OK" : "Sin archivo / Error")<< endl;
            cout << "- Funciones: "<< (okFunc ? "OK" : "Sin archivo / Error")<< endl;
            cout << "- Ventas   : "<< (okVent ? "OK" : "Sin archivo / Error")<< endl;
            system("pause");
            break;
        }
        case 0:
            break;
        default:
            cout << "\nOpcion invalida." <<endl;
            system("pause");
            break;
        }
    }
    while(opc !=0);
}
void menuRestaurar()
{
    int opc;
    do
    {
        system("cls");
        cout << "\tRESTAURAR COPIA DE SEGURIDAD" <<endl;
        cout << "----------------------------------" <<endl;
        cout << "1 - PELICULAS" <<endl;
        cout << "2 - SALAS" <<endl;
        cout << "3 - FUNCIONES" <<endl;
        cout << "4 - VENTAS" <<endl;
        cout << "5 - TODOS LOS ARCHIVOS" <<endl;
        cout << "----------------------------------" <<endl;
        cout << "0 - VOLVER" <<endl;
        cout << "OPCION: ";
        opc = leerEntero();
        if(opc >= 1 && opc <= 5)
        {
            cout << endl;
            if(opc == 1) cout << "RESTAURANDO PELICULAS.BKP . . ."<<endl;
            if(opc == 2) cout << "RESTAURANDO SALAS.BKP . . ."<<endl;
            if(opc == 3) cout << "RESTAURANDO FUNCIONES.BKP . . ."<<endl;
            if(opc == 4) cout << "RESTAURANDO VENTAS.BKP . . ."<<endl;
            if(opc == 5) cout << "RESTAURANDO TODOS LOS ARCHIVOS (.BKP) . . ."<<endl;
            if (!confirmarAleatorio())
            {
                cout << "\n[CANCELADO] Codigo incorrecto. No se modificaron los archivos." <<endl;
                system("pause");
                continue;
            }
        }
        switch (opc)
        {
        case 1:
            if(copiarBinario("backups/peliculas.bkp", "peliculas.dat"))
            {
                cout << "\nPELICULAS restaurado correctamente." <<endl;
            }
            else
            {
                cout << "\n[ERROR] No se encontro backups/peliculas.bkp" <<endl;
            }
            system("pause");
            break;
        case 2:
            if(copiarBinario("backups/salas.bkp", "salas.dat"))
            {
                cout << "\nSALAS restaurado correctamente." <<endl;
            }
            else
            {
                cout << "\n[ERROR] No se encontro backups/salas.bkp" <<endl;
            }
            system("pause");
            break;
        case 3:
            if(copiarBinario("backups/funciones.bkp", "funciones.dat"))
            {
                cout << "\nFUNCIONES restaurado correctamente." <<endl;
            }
            else
            {
                cout << "\n[ERROR] No se encontro backups/funciones.bkp" <<endl;
            }
            system("pause");
            break;
        case 4:
            if(copiarBinario("backups/ventas.bkp", "ventas.dat"))
            {
                cout << "\nVENTAS restaurado correctamente." <<endl;
            }
            else
            {
                cout << "\n[ERROR] No se encontro backups/ventas.bkp" <<endl;
            }
            system("pause");
            break;
        case 5:
        {
            bool okPeli= copiarBinario("backups/peliculas.bkp", "peliculas.dat");
            bool okSala= copiarBinario("backups/salas.bkp", "salas.dat");
            bool okFunc= copiarBinario("backups/funciones.bkp", "funciones.dat");
            bool okVent= copiarBinario("backups/ventas.bkp", "ventas.dat");

            cout << "\nResultado de restauracion:"<<endl;
            cout << "- Peliculas: "<< (okPeli ? "RESTAURADO" : "No existe .bkp")<< endl;
            cout << "- Salas    : "<< (okSala ? "RESTAURADO" : "No existe .bkp")<< endl;
            cout << "- Funciones: "<< (okFunc ? "RESTAURADO" : "No existe .bkp")<< endl;
            cout << "- Ventas   : "<< (okVent ? "RESTAURADO" : "No existe .bkp")<< endl;
            system("pause");
            break;
        }
        case 0:
            break;
        default:
            cout << "\nOpcion invalida." <<endl;
            system("pause");
            break;
        }
    }
    while(opc != 0);
}
void menuConfiguraciones()
{
    int opc;
    do
    {
        system("cls");
        cout << "MENU CONFIGURACION" <<endl;
        cout << "-------------------------------" <<endl;
        cout << "1 - REALIZAR COPIA DE SEGURIDAD" <<endl;
        cout << "2 - RESTAURAR COPIA DE SEGURIDAD" <<endl;
        cout << "-------------------------------" <<endl;
        cout << "0 - VOLVER" <<endl;
        cout << "OPCION: ";
        opc = leerEntero();
        switch(opc)
        {
        case 1:
            menuCopiaSeguridad();
            break;
        case 2:
            menuRestaurar();
            break;
        case 0:
            break;
        default:
            cout << "Opcion invalida" << endl;
            system("pause");
            break;
        }
    }
    while(opc != 0);
}

void menuConsultas(ArchivoPelicula &arcPeli, ArchivoFuncion &arcFuncion, ArchivoVenta &arcVentas)
{
    int opc;
    do
    {
        system("cls");
        cout << "\tMENU CONSULTAS" <<endl;
        cout << "-------------------------------" <<endl;
        cout << "1 - PELICULAS POR GENERO" <<endl;
        cout << "2 - PELICULAS POR TITULO" <<endl;
        cout << "3 - FUNCIONES POR PELICULA" <<endl;
        cout << "4 - FUNCIONES POR SALA" <<endl;
        cout << "5 - FUNCIONES POR FECHA" <<endl;
        cout << "6 - VENTAS POR FUNCION" <<endl;
        cout << "-------------------------------" <<endl;
        cout << "0 - VOLVER" <<endl;
        cout << "OPCION: ";
        opc = leerEntero();
        switch(opc)
        {
        case 1:
        {
            system("cls");
            int idGenero;
            Genero::mostrarGeneros();
            cout << "ID genero a consultar: ";
            idGenero = leerEntero();
            cout << endl;
            arcPeli.consultarGenero(idGenero);
            system("pause");
            break;
        }
        case 2:
        {
            system("cls");
            char texto[50];
            cout << "Titulo a buscar: ";
            leerTexto(texto, 50);
            cout << endl;
            arcPeli.consultarTitulo(texto);
            system("pause");
            break;
        }
        case 3:
            arcFuncion.consultarPorPelicula();
            break;
        case 4:
            arcFuncion.consultarPorSala();
            break;
        case 5:
            arcFuncion.consultarPorFecha();
            break;
        case 6:
            arcVentas.consultarPorFuncion();
            break;
        case 0:
            break;
        default:
            cout << "Opcion invalida" << endl;
            system("pause");
            break;
        }
    }
    while(opc != 0);
}

void menuListados(ArchivoPelicula &arcPeli, ArchivoSala &arcSala, ArchivoFuncion &arcFuncion, ArchivoVenta &arcVentas)
{
    int opc;
    do
    {
        system("cls");
        cout << "\tMENU LISTADOS" <<endl;
        cout << "-------------------------------" <<endl;
        cout << "1 - PELICULAS POR TITULO" <<endl;
        cout << "2 - PELICULAS POR DURACION" <<endl;
        cout << "3 - PELICULAS POR GENERO" <<endl;
        cout << "4 - SALAS POR CAPACIDAD" <<endl;
        cout << "5 - FUNCIONES POR FECHA" <<endl;
        cout << "6 - VENTAS POR MONTO (MENOR A MAYOR)" <<endl;
        cout << "7 - TODAS LAS VENTAS" <<endl;
        cout << "-------------------------------" <<endl;
        cout << "0 - VOLVER" <<endl;
        cout << "OPCION: ";
        opc = leerEntero();
        switch(opc)
        {
        case 1:
            arcPeli.listarPorTitulo();
            break;
        case 2:
            arcPeli.listarPorDuracion();
            break;
        case 3:
            arcPeli.listarPorGenero();
            break;
        case 4:
            arcSala.listarPorCapacidad();
            break;
        case 5:
            arcFuncion.listarPorFecha();
            break;
        case 6:
            arcVentas.listarPorMonto();
            break;
        case 7:
            system("cls");
            cout << "\n--- VENTAS REGISTRADAS ---" << endl;
            arcVentas.listarTodos();
            system("pause");
            break;
        case 0:
            break;
        default:
            cout << "Opcion invalida" << endl;
            system("pause");
            break;
        }
    }
    while(opc != 0);
}

static float precioPorTipoSala(int idTipo)
{
    switch(idTipo)
    {
    case DOS_D:
        return 5000.0f;
    case TRES_D:
        return 7000.0f;
    case VIP:
        return 9500.0f;
    default:
        return 0.0f;
    }
}

const char* nombreTipoSala(int idTipo)
{
    switch(idTipo)
    {
    case DOS_D:
        return "2D";
    case TRES_D:
        return "3D";
    case VIP:
        return "VIP";
    default:
        return "Desconocido";
    }
}
