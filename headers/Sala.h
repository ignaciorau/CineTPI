#pragma once
class Sala {
public:
	Sala();
	int getIDSala();
	int getCapacidad();
	int getIDTipo();
	bool getEliminado();
	void setIDSala(int valor);
	void setCapacidad(int valor);
	void setIDTipo(int valor);
	void setEliminado(bool valor);
	void cargar(int id);
	void mostrar();
	void mostrarTipos();
private:
	int idSala;
	int capacidad;
	int idTipo;
	bool eliminado;
};


enum TipoSala {
    DOS_D = 1,
    TRES_D = 2,
    VIP = 3
};

const int CAPACIDAD_MAXIMA = 30;
