#include "Ticket.h"
#include "Fecha.h"
#include "MetodoPago.h"
#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

Ticket::Ticket()
{
    idTicket=0;
    idCliente=0;
    idMetodoPago=0;
    total=0;
    eliminado = false;
}
int Ticket::getIdTicket()
{
    return idTicket;
}
int Ticket::getIdCliente()
{
    return idCliente;
}
int Ticket::getIdMetodoPago()
{
    return idMetodoPago;
}
Fecha Ticket::getFecha()
{
    return fecha;
}
float Ticket::getTotal()
{
    return total;
}
bool Ticket::getEliminado()
{
    return eliminado;
}
void Ticket::setIdCliente(int valor)
{
    idCliente=valor;
}
void Ticket::setIdMetodoPago(int valor)
{
    idMetodoPago=valor;
}
void Ticket::setFecha(Fecha valor)
{
    fecha=valor;
}
void Ticket::setTotal(float valor)
{
    total=valor;
}
void Ticket::setEliminado(bool valor)
{
    eliminado=valor;
}
void Ticket::cargar()
{
    cout<<"ID ticket: ";
    cin>>idTicket;
    cout<<"ID cliente: ";
    cin>>idCliente;
    cout<<"ID metodo de pago: ";
    cin>>idMetodoPago;
    fecha.cargar();
    cout<<"Total: ";
    cin>>total;
    eliminado=false;
}
void Ticket::mostrar()
{
    cout<<"Ticket: "<<idTicket<<" | Cliente: "<<idCliente<<" | Pago: "<<idMetodoPago<<" | ";
    fecha.mostrar();
    cout<<" | Total: $"<<total<<endl;
}
