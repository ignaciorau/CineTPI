#include <iostream>
#include <cstdio>
#include <cstring>
#include "Genero.h"
using namespace std;

Genero::Genero()
{
    idGenero=0;
    strcpy(descripcion,"");
}
int Genero::getGenero()
{
    return idGenero;
}
void Genero::setGenero(int valor)
{
    idGenero=valor;
}
const char* Genero::getDescripcion()
{
    return descripcion;
}
void Genero::setDescripcion(const char *valor)
{
    strncpy(descripcion,valor,29);
    descripcion[29]='\0';
}
void Genero::cargar()
{
    cout << "ID genero: ";
    cin>> idGenero;
    cout <<"Descripcion: ";
    leerTexto(descripcion,30);
}

void Genero::mostrar()
{
    cout << idGenero << " - "<<descripcion<<endl;
}

void Genero::mostrarGeneros()
{
    cout << "--- GENEROS ---" << endl;
    for(int i = 1; i <= 7; i++)
        cout << i << ". " << nombre(i) << endl;
}
const char* Genero::nombre(int idGenero)
{
    switch(idGenero)
    {
    case 1:
        return "Accion";
    case 2:
        return "Comedia";
    case 3:
        return "Drama";
    case 4:
        return "Terror";
    case 5:
        return "Ciencia Ficcion";
    case 6:
        return "Animacion";
    case 7:
        return "Otros";
    default:
        return "Otros";
    }
}
