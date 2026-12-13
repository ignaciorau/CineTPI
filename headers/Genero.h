#pragma once
#include <cstring>
#include "Funciones.h"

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
