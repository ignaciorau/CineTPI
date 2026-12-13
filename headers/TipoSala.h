#pragma once
#include <cstring>
#include "Funciones.h"

class TipoSala {
public:
	TipoSala();
	int getTipo();
	void setTipo(int valor);
	const char* getDescripcion();
	void setDescripcion(const char *valor);
	void cargar();
	void mostrar();
private:
	int idTipo;
	char descripcion[30];
};
