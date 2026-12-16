#include "Venta.h"
#include "Fecha.h"
#include <iostream>
#include <cstdio>
#include <cstring>
#include "Funciones.h"
using namespace std;

Venta::Venta()
{
    idTicket=0;
    idFuncion=0;
    idPelicula=0;
    idSala=0;
    idGenero=0;
    asiento=0;
    precio=0;
    eliminado=false;
}
int Venta::getIDVenta()
{
    return idTicket;
}
int Venta::getIDFuncion()
{
    return idFuncion;
}
int Venta::getIDPelicula()
{
    return idPelicula;
}
int Venta::getIDSala()
{
    return idSala;
}
int Venta::getIDGenero()
{
    return idGenero;
}
int Venta::getAsiento()
{
    return asiento;
}
float Venta::getPrecio()
{
    return precio;
}
Fecha Venta::getFechaFuncion()
{
    return fechaFuncion;
}
bool Venta::getEliminado()
{
    return eliminado;
}
void Venta::setIDVenta(int valor)
{
    idTicket=valor;
}
void Venta::setIDFuncion(int valor)
{
    idFuncion=valor;
}
void Venta::setIDPelicula(int valor)
{
    idPelicula=valor;
}
void Venta::setIDSala(int valor)
{
    idSala=valor;
}
void Venta::setIDGenero(int valor)
{
    idGenero=valor;
}
void Venta::setAsiento(int valor)
{
    asiento=valor;
}
void Venta::setPrecio(float valor)
{
    precio=valor;
}
void Venta::setFechaFuncion(Fecha valor)
{
    fechaFuncion=valor;
}
void Venta::setEliminado(bool valor)
{
    eliminado=valor;
}
void Venta::cargar()
{
    cout<<"ID ticket de la venta: ";
    cin>>idTicket;
    eliminado=false;
}
void Venta::mostrar()
{
    cout<<"ID #"<<idTicket<<" | Funcion: "<<idFuncion
        <<" | Sala: "<<nombreTipoSala(idSala)
        <<" | Asiento: "<<asiento<<" | $"<<precio<<endl;
}
