#pragma once
#include "Sala.h"
class ArchivoFuncion;
class ArchivoSala
{
    public:
        ArchivoSala(const char *nombre);
        Sala leerRegistro(int pos);
        bool escribirRegistro(Sala reg);
        bool modificarRegistro(Sala reg, int pos);
        int buscarPorID(int id);
        void alta();
        bool bajaLogica(int id);
        void listarTodos();
        int contarRegistros();
        bool modificarPorId(int id, ArchivoFuncion &arcFuncion);
        void listarPorCapacidad();
    private:
        char nombreArchivo[50];
};
