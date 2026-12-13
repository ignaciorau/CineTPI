#pragma once
class Fecha {
public:
	Fecha();
	int getDia();
	int getMes();
	int getAnio();
	int getHoraFuncion();
	void setDia(int valor);
	void setMes(int valor);
	void setAnio(int valor);
	void setHoraFuncion(int valor);
	bool esAnterior(Fecha otra);
	void cargar();
	
	void mostrar();

private:
	int dia, mes,anio,horaFuncion;
};

