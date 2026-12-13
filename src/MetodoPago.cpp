#include "MetodoPago.h"
#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

MetodoPago::MetodoPago()
{
    idMetodoPago=0;
    strcpy(nombre,"");
    eliminado=false;
}
int MetodoPago::getIdMetodoPago()
{
    return idMetodoPago;
}
const char* MetodoPago::getNombre()
{
    return nombre;
}
bool MetodoPago::getEliminado()
{
    return eliminado;
}
void MetodoPago::setIdMetodoPago(int valor)
{
    idMetodoPago=valor;
}
void MetodoPago::setNombre(const char *valor)
{
    strncpy(nombre, valor, 29);
    nombre[29]='\0';
}
void MetodoPago::setEliminado(bool valor)
{
    eliminado=valor;
}
void MetodoPago::cargar()
{
    cout<<"ID metodo de pago: ";
    cin>>idMetodoPago;
    cout <<"Nombre: ";
    leerTexto(nombre,30);
    eliminado=false;
}
void MetodoPago::mostrar()
{
    cout<<idMetodoPago<<" - "<<nombre<<endl;
}
