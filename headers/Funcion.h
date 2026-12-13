#pragma once
#include "Fecha.h"
#include "Sala.h"
class ArchivoPelicula;
class ArchivoSala;
class Funcion
{
    public:
        Funcion();
        int getIDFuncion();
        int getIDPelicula();
        int getIDSala();
        Fecha getFechaFuncion();
        int getAsientosVendidos();
        bool getAsientoOcupado(int numero);
        bool getEliminado();
        void setIDFuncion(int valor);
        void setIDPelicula(int valor);
        void setIDSala(int valor);
        void setFechaFuncion(Fecha valor);
        void setAsientos(int valor);
        void setAsientoOcupado(int numero, bool valor);
        void setEliminado(bool valor);
        void cargar(int id, ArchivoPelicula &arcPeli, ArchivoSala &arcSala);
        void mostrar();
    private:
        int idFuncion;
        int idPelicula;
        int idSala;
        Fecha fechaFuncion;
        int asientosVendidos;
        bool asientos[CAPACIDAD_MAXIMA];
        bool eliminado;
};
