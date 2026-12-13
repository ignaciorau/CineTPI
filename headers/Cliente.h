#pragma once
#include<cstring>
#include "Funciones.h"

class Cliente {
public:
	Cliente();
	int getIdCliente();
	const char* getNombre();
	const char* getApellido();
	int getDni();
	bool getEliminado();
	void setIdCliente(int valor);
	void setNombre(const char *valor);
	void setApellido(const char *valor);
	void setDni(int valor);
	void setEliminado(bool valor);
	void cargar();
	void mostrar();
private:
	int idCliente;
	char nombre[30];
	char apellido[30];
	int dni;
	bool eliminado;
};
