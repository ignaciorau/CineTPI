#include <iostream>
#include <cstring>
#include "Funcion.h"
#include "ArchivoPelicula.h"
#include "ArchivoSala.h"
#include "Funciones.h"
#include "Fecha.h"
using namespace std;

Funcion::Funcion()
{
    idFuncion=0;
    idPelicula=0;
    idSala=0;
    asientosVendidos=0;
    eliminado=false;
    for(int i = 0; i < CAPACIDAD_MAXIMA; i++)
    {
        asientos[i] = false;
    }
}
int Funcion::getIDFuncion()
{
    return idFuncion;
}
int Funcion::getIDPelicula()
{
    return idPelicula;
}
int Funcion::getIDSala()
{
    return idSala;
}
Fecha Funcion::getFechaFuncion()
{
    return fechaFuncion;
}
int Funcion::getAsientosVendidos()
{
    return asientosVendidos;
}
bool Funcion::getAsientoOcupado(int numero)
{
    if(numero < 1 || numero > CAPACIDAD_MAXIMA) return false;
    return asientos[numero - 1];
}
bool Funcion::getEliminado()
{
    return eliminado;
}
void Funcion::setIDFuncion(int valor)
{
    idFuncion=valor;
}
void Funcion::setIDPelicula(int valor)
{
    idPelicula=valor;
}
void Funcion::setIDSala(int valor)
{
    idSala=valor;
}
void Funcion::setFechaFuncion(Fecha valor)
{
    fechaFuncion=valor;
}
void Funcion::setAsientos(int valor)
{
    asientosVendidos=valor;
}
void Funcion::setAsientoOcupado(int numero, bool valor)
{
    if(numero < 1 || numero > CAPACIDAD_MAXIMA) return;
    asientos[numero - 1] = valor;
}
void Funcion::setEliminado(bool valor)
{
    eliminado=valor;
}
void Funcion::cargar(int id, ArchivoPelicula &arcPeli, ArchivoSala &arcSala)
{
    idFuncion = id;

    arcPeli.listarTodos();
    do {
        cout << "ID pelicula: ";
        idPelicula = leerEntero();
        int pos = arcPeli.buscarPorID(idPelicula);

        if(pos == -1) {
            cout << "[ERROR] No existe una pelicula con ese ID." << endl;
            idPelicula = 0;
        } else if(arcPeli.leerRegistro(pos).getEliminado()) {
            cout << "[ERROR] La pelicula esta dada de baja." << endl;
            idPelicula = 0;
        }
    } while(idPelicula <= 0);

    arcSala.listarTodos();
    do {
        cout << "ID sala: ";
        idSala = leerEntero();
        int pos = arcSala.buscarPorID(idSala);

        if(pos == -1) {
            cout << "[ERROR] No existe una sala con ese ID." << endl;
            idSala = 0;
        } else if(arcSala.leerRegistro(pos).getEliminado()) {
            cout << "[ERROR] La sala esta dada de baja." << endl;
            idSala = 0;
        }
    } while(idSala <= 0);

    cout << "--- Fecha de la funcion ---" << endl;
    fechaFuncion.cargar();

    int hora;
    do{
        cout << "Hora (0 - 23): ";
        hora = leerEntero();
        if(hora < 0 || hora >23){
            cout << "\n[ERROR] La hora debe estar entre 0 y 23."<<endl;
        }
    }while(hora < 0 || hora >23);
    fechaFuncion.setHoraFuncion(hora);
    asientosVendidos = 0;
    eliminado = false;
}
void Funcion::mostrar()
{
    cout <<"Funcion: "<<idFuncion<<" | Pelicula: "<<idPelicula<<" | Sala: "<<idSala<<" | ";
    fechaFuncion.mostrar();
    cout <<" | Vendidos: "<<asientosVendidos<<endl;
}
