#include "DetalleVenta.h"
#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

DetalleVenta::DetalleVenta()
{
    idFuncion=0;
    idDetalle=0;
    idTicket=0;
    asiento=0;
    precio=0;
    eliminado=false;
    cantidadEntradas=0;
}
int DetalleVenta::getIdDetalle()
{
    return idDetalle;
}
int DetalleVenta::getIdTicket()
{
    return idTicket;
}
int DetalleVenta::getIdFuncion()
{
    return idFuncion;
}
int DetalleVenta::getAsiento()
{
    return asiento;
}
float DetalleVenta::getPrecio()
{
    return precio;
}
bool DetalleVenta::getEliminado()
{
    return eliminado;
}
int DetalleVenta::getCantidadEntradas()
{
    return cantidadEntradas;
}
void DetalleVenta::setIdFuncion(int valor)
{
    idFuncion=valor;
}
void DetalleVenta::setIdDetalle(int  valor)
{
    idDetalle=valor;
}
void DetalleVenta::setIdTicket(int valor)
{
    idTicket=valor;
}
void DetalleVenta::setAsiento(int valor)
{
    asiento=valor;
}
void DetalleVenta::setPrecio(float valor)
{
    precio=valor;
}
void DetalleVenta::setEliminado(bool valor)
{
    eliminado=valor;
}
void DetalleVenta::setCantidadEntradas(int valor)
{
    cantidadEntradas=valor;
}
void DetalleVenta::cargar()
{
    cout <<"ID detalle: ";
    cin>>idDetalle;
    cout <<"ID ticket: ";
    cin>>idTicket;
    cout <<"ID funcion: ";
    cin>>idFuncion;
    cout <<"Asiento: ";
    cin>>asiento;
    cout <<"Precio: ";
    cin>>precio;
    cout <<"Cantidad de entradas: ";
    cin>>cantidadEntradas;
    eliminado= false;
}
void DetalleVenta::mostrar()
{
    cout<<"Detalle: "<<idDetalle<<" | Ticket: "<<idTicket<<" | Funcion: "<<idFuncion<<" | Asiento: "<<asiento<<" | $"<<precio<<" | Cant: "<<cantidadEntradas<<endl;
}
