#pragma once
#include <cstring>
#include "Funciones.h"

enum TipoGenero {
    ACCION = 1,
    COMEDIA = 2,
    DRAMA = 3,
    TERROR = 4,
    CIENCIA_FICCION = 5,
    ANIMACION = 6,
    OTRO = 7
};

class Genero {
public:
	Genero();
	int getGenero();
	void setGenero(int valor);
	const char* getDescripcion();
	void setDescripcion(const char *valor);
	void cargar();
	void mostrar();
	static const char* nombre(int idGenero);
	static void mostrarGeneros();
private:
	int idGenero;
	char descripcion[30];
};
