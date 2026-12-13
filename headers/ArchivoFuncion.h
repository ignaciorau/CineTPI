#pragma once
#include "Funcion.h"
class ArchivoPelicula;
class ArchivoSala;
class ArchivoFuncion
{
    public:
        ArchivoFuncion(const char *nombre);
        Funcion leerRegistro(int pos);
        bool escribirRegistro(Funcion reg);
        bool modificarRegistro(Funcion reg, int pos);
        int buscarPorID(int id);
        void alta(ArchivoPelicula &arcPeli, ArchivoSala &arcSala);
        bool bajaLogica(int id);
        bool modificarPorId(int id, ArchivoPelicula &arcPeli, ArchivoSala &arcSala);
        void listarTodos();
        int contarRegistros();
        int contarTodos();
        void listarPorFecha();
        void consultarPorPelicula();
        void consultarPorSala();
        void consultarPorFecha();
        void listarPorPelicula(int idPelicula);
        bool venderAsiento(int idFuncion, int numeroAsiento, int capacidad);
        bool liberarAsiento(int idFuncion, int numeroAsiento);
        int maxAsientoOcupadoPorSala(int idSala);
        void listarPorVentas();
    private:
        char nombreArchivo[50];
};
