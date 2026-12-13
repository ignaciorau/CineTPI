#pragma once
#include "Pelicula.h"
class ArchivoPelicula {
public:
	ArchivoPelicula(const char *nombre);
	Pelicula leerRegistro(int pos);
	bool escribirRegistro(Pelicula reg);
	bool modificarRegistro(Pelicula reg, int pos);
	int buscarPorID(int id);
	void alta();
	bool bajaLogica(int id);
	void listarTodos();
	bool modificarPorId(int id);
	void listarPorTitulo();
	void listarPorDuracion();
	void listarPorGenero();
	void consultarGenero(int idGenero);
	void consultarTitulo(const char *texto);
    void peliPorGenero();
	int contarRegistros();
private:
	char nombreArchivo[50];
};
