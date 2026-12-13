#include "Cliente.h"
#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

Cliente::Cliente()
{
    idCliente=0;
    strcpy(nombre,"");
    strcpy(apellido,"");
    dni=0;
    eliminado = false;
}

int Cliente::getIdCliente()
{
    return idCliente;
}
const char* Cliente::getNombre()
{
    return nombre;
}
const char* Cliente::getApellido()
{
    return apellido;
}
int Cliente::getDni()
{
    return dni;
}

bool Cliente::getEliminado()
{
    return eliminado;
}

void Cliente::setIdCliente(int valor)
{
    idCliente= valor;
}

void Cliente::setNombre(const char *valor)
{
    strncpy(nombre, valor, 29);
    nombre[29]='\0';
}
void Cliente::setApellido(const char *valor)
{
    strncpy(apellido, valor, 29);
    apellido[29]='\0';
}

void Cliente::setDni(int valor)
{
    dni=valor;
}
void Cliente::setEliminado(bool valor)
{
    eliminado=valor;
}

void Cliente::cargar()
{
    cout<<"ID Cliente: ";
    cin>>idCliente;
    cout<<"Nombre: ";
    leerTexto(nombre,30);
    cout<<"Apellido: ";
    leerTexto(apellido,30);
    cout <<"DNI: ";
    cin>> dni;
    eliminado = false;
}
void Cliente::mostrar()
{
    cout<<"Cliente "<<idCliente<<": "<<apellido<<", "<<nombre<<" | DNI: "<<dni<<endl;
}
