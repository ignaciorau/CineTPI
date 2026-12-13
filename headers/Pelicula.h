#pragma once
#include <cstring>
#include "Funciones.h"

class Pelicula {
public:
	Pelicula();
	int getIDPelicula();
	const char* getTitulo();
	int getIDGenero();
	int getDuracionMinutos();
	bool getEliminado();
	void setIDPelicula(int valor);
	void setTitulo(const char *valor);
	void setIDGenero(int valor);
	void setDuracionMinutos(int valor);
	void setEliminado(bool valor);
	void cargar(int id);
	void mostrar();
private:
	int idPelicula;
	char titulo[50];
	int idGenero;
	int duracionMinutos;
	bool eliminado;
};
