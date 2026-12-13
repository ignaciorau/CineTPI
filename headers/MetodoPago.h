#pragma once
#include <cstring>
#include "Funciones.h"

class MetodoPago {
public:
	MetodoPago();
	int getIdMetodoPago();
	const char* getNombre();
	bool getEliminado();
	void setIdMetodoPago(int valor);
	void setNombre(const char *valor);
	void setEliminado(bool valor);
	void cargar();
	void mostrar();
private:
	int idMetodoPago;
	char nombre[30];
	bool eliminado;
};
