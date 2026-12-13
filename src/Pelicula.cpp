#include <iostream>
#include <cstdio>
#include <cstring>
#include "Pelicula.h"
#include "Genero.h"
using namespace std;
Pelicula::Pelicula()
{
    idPelicula =0;
    strcpy(titulo,"");
    idGenero=0;
    duracionMinutos=0;
    eliminado=false;
}
int Pelicula::getIDPelicula()
{
    return idPelicula;
}
const char* Pelicula::getTitulo()
{
    return titulo;
}
int Pelicula::getIDGenero()
{
    return idGenero;
}
int Pelicula::getDuracionMinutos()
{
    return duracionMinutos;
}
bool Pelicula::getEliminado()
{
    return eliminado;
}
void Pelicula::setIDPelicula(int valor)
{
    idPelicula=valor;
}
void Pelicula::setTitulo(const char *valor)
{
    strncpy(titulo,valor,49);
    titulo[49] = '\0';
}
void Pelicula::setIDGenero(int valor)
{
    idGenero = valor;
}
void Pelicula::setDuracionMinutos(int valor)
{
    duracionMinutos=valor;
}
void Pelicula::setEliminado(bool valor)
{
    eliminado = valor;
}
void Pelicula::cargar(int id)
{
    idPelicula=id;

    do {
        cout<<"Titulo: ";
        leerTexto(titulo,50);
        if(strlen(titulo)==0) cout << "[ERROR] El titulo no puede quedar vacio." << endl;
    } while(strlen(titulo)==0);

    cout << endl;
    Genero::mostrarGeneros();

    do {
        cout<<"ID Genero: ";
        idGenero = leerEntero();
        if(idGenero < 1 || idGenero > 7) cout << "[ERROR] El genero debe estar entre 1 y 7." << endl;
    } while(idGenero < 1 || idGenero > 7);

    do {
        cout<<"Duracion: ";
        duracionMinutos = leerEntero();
        if(duracionMinutos <= 0 || duracionMinutos > 400) cout << "[ERROR] La duracion debe estar entre 1 y 400 minutos." << endl;
    } while(duracionMinutos <= 0 || duracionMinutos > 400);

    eliminado=false;
}
void Pelicula::mostrar()
{
    cout<<"ID: "<<idPelicula<<" | "<<titulo<<" | Genero: "<<idGenero<< " (" <<Genero::nombre(idGenero) << ") " <<" | "<<duracionMinutos<<" min"<<endl;
}
