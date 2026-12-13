#include "ArchivoSala.h"
#include "Sala.h"
#include "ArchivoFuncion.h"
#include "Funciones.h"
#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>

using namespace std;

ArchivoSala::ArchivoSala(const char *nombre)
{
    strncpy(nombreArchivo, nombre,49);
    nombreArchivo[49]='\0';
}
Sala ArchivoSala::leerRegistro(int pos)
{
    Sala reg;
    FILE *p=fopen(nombreArchivo, "rb");
    if(p ==NULL) return reg;
    fseek(p,pos*sizeof(Sala), SEEK_SET);
    fread(&reg, sizeof(Sala),1,p);
    fclose(p);
    return reg;
}
bool ArchivoSala::escribirRegistro(Sala reg)
{
    FILE *p=fopen(nombreArchivo, "ab");
    if(p==NULL) return false;
    bool ok=fwrite(&reg, sizeof(Sala),1,p) == 1;
    fclose(p);
    return ok;
}
bool ArchivoSala::modificarRegistro(Sala reg, int pos)
{
    FILE *p=fopen(nombreArchivo, "rb+");
    if(p==NULL) return false;
    fseek(p,pos*sizeof(Sala),SEEK_SET);
    bool ok=fwrite(&reg, sizeof(Sala),1,p) == 1;
    fclose(p);
    return ok;
}
bool ArchivoSala::bajaLogica(int id)
{
    int pos = buscarPorID(id);

    if(pos == -1){
        return false;
    }

    Sala reg = leerRegistro(pos);
    if(reg.getEliminado()) return false;

    reg.setEliminado(true);
    return modificarRegistro(reg, pos);
}

void ArchivoSala::alta()
{
    Sala reg;
    int id;

    do {
        cout << "ID sala: ";
        id = leerEntero();

        if (id <= 0) {
            cout << "[ERROR] El ID debe ser mayor a 0." << endl;
        } else if (buscarPorID(id) != -1) {
            cout << "[ERROR] Sala ya existente. Ingrese otro ID." << endl;
            id = 0; /// para que vuelva a pedir el ID
        }
    } while (id <= 0);

    reg.cargar(id);

    if(escribirRegistro(reg)){
        cout << "Sala guardada."<<endl;
    }else {
        cout <<"No se pudo guardar."<<endl;
    }
}

void ArchivoSala::listarTodos()
{
    Sala reg;
    FILE *p = fopen(nombreArchivo,"rb");
    if(p==NULL) {
        cout <<"No hay registros."<<endl;
        system("pause");
        return;
    }
    while(fread(&reg, sizeof(Sala),1,p)== 1){
        if(!reg.getEliminado()){
            reg.mostrar();
        }
    }
    fclose(p);
}


bool ArchivoSala::modificarPorId(int id, ArchivoFuncion &arcFuncion) {
    Sala reg;
    int capacidad, idTipo;

    int pos = buscarPorID(id);

    if (pos == -1) return false;

    reg = leerRegistro(pos);

    if (reg.getEliminado()) return false;

    int maxAsiento = arcFuncion.maxAsientoOcupadoPorSala(id);

    do {
        cout << "Nueva capacidad: ";
        capacidad = leerEntero();
        if(capacidad <= 0 || capacidad > CAPACIDAD_MAXIMA)
            cout << "[ERROR] La capacidad debe estar entre 1 y " << CAPACIDAD_MAXIMA << "." << endl;
        else if(capacidad < maxAsiento)
            cout << "[ERROR] La sala tiene vendido el asiento " << maxAsiento << "." << endl;
    } while(capacidad <= 0 || capacidad > CAPACIDAD_MAXIMA || capacidad < maxAsiento);

    reg.setCapacidad(capacidad);

    do {
        reg.mostrarTipos();

        cout << "Nuevo tipo de sala: ";
        idTipo = leerEntero();

        if (idTipo < DOS_D || idTipo > VIP) {
            cout << "Ingrese un valor valido." << endl;
        }

    } while (idTipo < DOS_D || idTipo > VIP);

    reg.setIDTipo(idTipo);

    return modificarRegistro(reg, pos);
}

int ArchivoSala::contarRegistros() {
    Sala reg;
    int cantidad = 0;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return 0;
    while(fread(&reg, sizeof(Sala),1,p)==1)
    {
        if(!reg.getEliminado()){
         cantidad ++;
        }
    }
    fclose(p);
    return cantidad;
}

int ArchivoSala::buscarPorID(int id)
{
    Sala reg;
    int pos=0;
    FILE *p=fopen(nombreArchivo,"rb");
    if(p==NULL) return -1;
    while(fread(&reg,sizeof(Sala),1,p)==1)
    {
        if(reg.getIDSala()==id)
        {
            fclose(p);
            return pos;
        }
        pos++;
    }
    fclose(p);
    return -1;
}

void ArchivoSala::listarPorCapacidad(){
    Sala reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == nullptr) {
        cout << "No hay registros." << endl;
        system("pause");
        return;
    }
    int cantidad = contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay salas cargadas actualmente." << endl;
        system("pause");
        fclose(p);
        return;
    }

    Sala *v = new Sala[cantidad];
    rewind(p); /// devuelve el puntero al principio del archivo

    int i = 0;

    while(fread(&reg, sizeof(Sala), 1, p) == 1){
        if (!reg.getEliminado()) v[i++] = reg;
    }
    fclose(p);
    /// orden por capacidad
    for (int i = 0; i < cantidad - 1;i++){
        for(int j = 0; j < cantidad - 1 - i; j++){
            if(v[j].getCapacidad() < v[j + 1].getCapacidad()) {
                Sala aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
        }
    }
    system("cls");
    for (int k = 0; k < cantidad; k++) {
            v[k].mostrar();
    }
    system("pause");
            delete[] v;
}
