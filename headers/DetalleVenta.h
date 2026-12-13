#pragma once
class DetalleVenta {
public:
	DetalleVenta();
	int getIdDetalle();
	int getIdTicket();
	int getIdFuncion();
	int getAsiento();
	float getPrecio();
	bool getEliminado();
	int getCantidadEntradas();
	void setIdFuncion(int valor);
	void setIdDetalle(int  valor);
	void setIdTicket(int valor);
	void setAsiento(int valor);
	void setPrecio(float valor);
	void setEliminado(bool valor);
	void setCantidadEntradas(int valor);
	void cargar();
	void mostrar();
private:
	int idFuncion;
	int idDetalle;
	int idTicket;
	int asiento;
	float precio;
	bool eliminado;
	int cantidadEntradas;
};


