#pragma once
#include "Fecha.h"
class Ticket {
public:
	Ticket();
	int getIdTicket();
	int getIdCliente();
	int getIdMetodoPago();
	Fecha getFecha();
	float getTotal();
	bool getEliminado();
	void setIdCliente(int valor);
	void setIdMetodoPago(int valor);
	void setFecha(Fecha valor);
	void setTotal(float valor);
	void setEliminado(bool valor);
	void cargar();
	void mostrar();
private:
	int idTicket;
	int idCliente;
	int idMetodoPago;
	Fecha fecha;
	float total;
	bool eliminado;
};

