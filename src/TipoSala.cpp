#include <iostream>
#include <cstdio>
#include <cstring>
#include "TipoSala.h"
using namespace std;

TipoSala::TipoSala() {
	idTipo =0;
	strcpy(descripcion,"");
}
int TipoSala::getTipo(){
	return idTipo;
}
void TipoSala::setTipo(int valor){
	idTipo=valor;
}
const char* TipoSala::getDescripcion() {
	return descripcion;
}
void TipoSala::setDescripcion(const char *valor) {
	strncpy(descripcion, valor, 29);
	descripcion[29] = '\0';
}
void TipoSala::cargar() {
	cout << "ID tipo de sala: ";
	cin >> idTipo;
	cout << "Descripcion: ";
	leerTexto(descripcion,30);
}
void TipoSala::mostrar() {
	cout << idTipo << " - " << descripcion << endl;
}
