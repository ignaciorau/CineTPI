#pragma once
#include "Venta.h"
class ArchivoVenta
{
    public:
        ArchivoVenta(const char *nombre);
        Venta leerRegistro(int pos);
        bool escribirRegistro(Venta reg);
        bool modificarRegistro(Venta reg, int pos);
        int buscarPorID(int id);
        int contarTodos();
        int leerTodos(Venta *destino, int maximo);
        void alta();
        bool bajaLogica(int id);
        void listarTodos();
        void listarPorMonto();
        void consultarPorFuncion();
    private:
        char nombreArchivo [50];
};

