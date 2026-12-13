#include "Sala.h"
#include "Funciones.h"
#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

Sala::Sala()
{
    idSala = 0;
    capacidad = 0;
    idTipo = 0;
    eliminado = false;
}
int Sala::getIDSala()
{
    return idSala;
}
int Sala::getCapacidad()
{
    return capacidad;
}
int Sala::getIDTipo()
{
    return idTipo;
}
bool Sala::getEliminado()
{
    return eliminado;
}
void Sala::setIDSala(int valor)
{
    idSala = valor;
}
void Sala::setCapacidad(int valor)
{
    capacidad = valor;
}
void Sala::setIDTipo(int valor)
{
    idTipo = valor;
}
void Sala::setEliminado(bool valor)
{
    eliminado = valor;
}
void Sala::cargar(int id)
{
    idSala = id;

    do {
        cout << "Capacidad: ";
        capacidad = leerEntero();
        if(capacidad <= 0 || capacidad > CAPACIDAD_MAXIMA)
            cout << "[ERROR] La capacidad debe estar entre 1 y " << CAPACIDAD_MAXIMA << "." << endl;
    } while(capacidad <= 0 || capacidad > CAPACIDAD_MAXIMA);

    do {
        mostrarTipos();
        cout << "ID tipo de sala: ";
        idTipo = leerEntero();
        if (idTipo < DOS_D || idTipo > VIP)
            cout << "Ingrese un valor valido (1-3)." << endl;
    } while (idTipo < DOS_D || idTipo > VIP);

    eliminado = false;
}
void Sala::mostrar()
{
    cout << "Sala: " << idSala << " | Capacidad: " << capacidad << " | Tipo: " << idTipo << endl;
}

void Sala::mostrarTipos(){
    cout << "-- Tipos de salas --" << endl;
    cout << DOS_D << ". " << nombreTipoSala(DOS_D) << endl;
    cout << TRES_D << ". " << nombreTipoSala(TRES_D) << endl;
    cout << VIP << ". " << nombreTipoSala(VIP) << endl;
}
