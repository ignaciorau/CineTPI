#pragma once
#include "Fecha.h"

class Venta {
public:
	Venta();
	int getIDVenta();
	int getIDFuncion();
	int getIDPelicula();
	int getIDSala();
	int getIDGenero();
	int getAsiento();
	float getPrecio();
	Fecha getFechaFuncion();
	bool getEliminado();
	void setIDVenta(int valor);
	void setIDFuncion(int valor);
	void setIDPelicula(int valor);
	void setIDSala(int valor);
	void setIDGenero(int valor);
	void setAsiento(int valor);
	void setPrecio(float valor);
	void setFechaFuncion(Fecha valor);
	void setEliminado(bool valor);
	void cargar();
	void mostrar();
private:
	int idTicket;
	int idFuncion;
	int idPelicula;
	int idSala;
	int idGenero;
	int asiento;
	float precio;
	Fecha fechaFuncion;
	bool eliminado;
};
