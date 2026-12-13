#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "ArchivoFuncion.h"
#include "ArchivoPelicula.h"
#include "ArchivoSala.h"
#include "Funciones.h"

using namespace std;
ArchivoFuncion::ArchivoFuncion(const char *nombre)
{
    strncpy(nombreArchivo,nombre,49);
    nombreArchivo[49] = '\0';
}
Funcion ArchivoFuncion::leerRegistro(int pos)
{
    Funcion reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if(p==NULL){
        return reg;
    }
    fseek(p,pos*sizeof(Funcion), SEEK_SET);
    fread(&reg, sizeof(Funcion),1,p);
    fclose(p);
    return reg;
}
bool ArchivoFuncion::escribirRegistro(Funcion reg)
{
    FILE *p=fopen(nombreArchivo,"ab");
    if(p==NULL){
        return false;
    }
    bool ok=fwrite(&reg,sizeof(Funcion),1,p)==1;
    fclose(p);
    return ok;
}
bool ArchivoFuncion::modificarRegistro(Funcion reg, int pos)
{
    FILE *p=fopen(nombreArchivo, "rb+");
    if(p==NULL){
        return false;
    }
    fseek(p,pos*sizeof(Funcion),SEEK_SET);
    bool ok=fwrite(&reg,sizeof(Funcion),1,p)==1;
    fclose(p);
    return ok;
}
int ArchivoFuncion::buscarPorID(int id)
{
    Funcion reg;
    int pos=0;
    FILE *p=fopen(nombreArchivo, "rb");
    if(p==NULL){
        return -1;
    }
    while(fread(&reg,sizeof(Funcion),1,p)==1){
        if(reg.getIDFuncion()==id){
            fclose(p);
            return pos;
        }
        pos++;
    }
    fclose(p);
    return -1;
}
void ArchivoFuncion::alta(ArchivoPelicula &arcPeli, ArchivoSala &arcSala)
{
    Funcion reg;
    int id;

    if(arcPeli.contarRegistros() == 0) {
        cout << "[ERROR] No hay peliculas cargadas." << endl;
        return;
    }
    if(arcSala.contarRegistros() == 0) {
        cout << "[ERROR] No hay salas cargadas." << endl;
        return;
    }

    do {
        cout << "ID funcion: ";
        id = leerEntero();

        if(id <= 0) {
            cout << "[ERROR] El ID debe ser mayor a 0." << endl;
        } else if(buscarPorID(id) != -1) {
            cout << "[ERROR] Funcion ya existente. Ingrese otro ID." << endl;
            id = 0;
        }
    } while(id <= 0);

    reg.cargar(id, arcPeli, arcSala);

    if(escribirRegistro(reg)){
        cout << "Funcion guardada."<<endl;
    }else
    {
        cout << "No se pudo guardar." <<endl;
    }
}
bool ArchivoFuncion::bajaLogica(int id)
{
    int pos=buscarPorID(id);
    if(pos==-1){
        return false;
    }
    Funcion reg = leerRegistro(pos);
    if(reg.getEliminado()) {
        cout << "Funcion ya eliminada." << endl;
        return false;
    };
    reg.setEliminado(true);
    return modificarRegistro(reg,pos);
}
void ArchivoFuncion::listarTodos()
{
    Funcion reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if(p==NULL){
        cout <<"No hay registros."<<endl;
        system("pause");
        return;
    }
    while(fread(&reg,sizeof(Funcion),1,p)==1){
        if(!reg.getEliminado()){
            reg.mostrar();
        }
    }
    fclose(p);
}
bool ArchivoFuncion::modificarPorId(int id, ArchivoPelicula &arcPeli, ArchivoSala &arcSala)
{
    int pos = buscarPorID(id);

    if(pos == -1) return false;

    Funcion reg = leerRegistro(pos);

    if(reg.getEliminado()) return false;

    if(arcPeli.contarRegistros() == 0) {
        cout << "[ERROR] No hay peliculas cargadas." << endl;
        return false;
    }
    if(arcSala.contarRegistros() == 0) {
        cout << "[ERROR] No hay salas cargadas." << endl;
        return false;
    }

    int vendidos = reg.getAsientosVendidos();
    int salaOriginal = reg.getIDSala();

    reg.cargar(id, arcPeli, arcSala);

    if(vendidos > 0 && reg.getIDSala() != salaOriginal)
    {
        cout << "[ERROR] No se puede cambiar la sala de una funcion con asientos vendidos." << endl;
        return false;
    }

    reg.setAsientos(vendidos);

    return modificarRegistro(reg, pos);
}
int ArchivoFuncion::contarRegistros()
{
    Funcion reg;
    int cantidad=0;
    FILE *p=fopen(nombreArchivo,"rb");
    if(p==NULL) return 0;
    while(fread(&reg,sizeof(Funcion),1,p)==1)
    {
        if(!reg.getEliminado()){
            cantidad++;
        }
    }
    fclose(p);
    return cantidad;
}
int ArchivoFuncion::contarTodos()
{
    Funcion reg;
    int cantidad=0;
    FILE *p=fopen(nombreArchivo,"rb");
    if(p==NULL) return 0;
    while(fread(&reg,sizeof(Funcion),1,p)==1)
    {
        cantidad++;
    }
    fclose(p);
    return cantidad;
}
void ArchivoFuncion::listarPorFecha()
{
    Funcion reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL) {
        cout << "No hay registros." << endl;
        system("pause");
        return;
    }
    int cantidad = contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay funciones cargadas actualmente." << endl;
        fclose(p);
        return;
    }

    Funcion *v = new Funcion[cantidad];
    rewind(p);

    int i = 0;

    while(fread(&reg, sizeof(Funcion), 1, p) == 1){
        if (!reg.getEliminado()) v[i++] = reg;
    }
    fclose(p);
    for (int j = 0; j < cantidad - 1;j++){
        for(int k = 0; k < cantidad - 1 - j; k++){
            if(v[k].getFechaFuncion().esAnterior(v[k + 1].getFechaFuncion())) {
                Funcion aux = v[k];
                v[k] = v[k + 1];
                v[k + 1] = aux;
            }
        }
    }
    system("cls");
    for (int m = 0; m < cantidad; m++) {
            v[m].mostrar();
    }
    system("pause");
    delete[] v;
}
void ArchivoFuncion::consultarPorPelicula()
{
    Funcion reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL)
    {
        cout << "No hay registros."<<endl;
        system("pause");
        return;
    }
    system("cls");
    int idPelicula;
    cout << "ID pelicula a consultar: ";
    idPelicula = leerEntero();
    cout << endl;
    int cantidad = 0;
    while(fread(&reg, sizeof(Funcion), 1, p) == 1)
    {
        if(!reg.getEliminado() && reg.getIDPelicula() == idPelicula)
        {
            reg.mostrar();
            cantidad++;
        }
    }
    fclose(p);
    if(cantidad == 0){
        cout << "No hay funciones de esa pelicula."<<endl;
    }
    system("pause");
}
void ArchivoFuncion::consultarPorSala()
{
    Funcion reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL)
    {
        cout << "No hay registros."<<endl;
        system("pause");
        return;
    }
    system("cls");
    int idSala;
    cout << "ID sala a consultar: ";
    idSala = leerEntero();
    cout << endl;
    int cantidad = 0;
    while(fread(&reg, sizeof(Funcion), 1, p) == 1)
    {
        if(!reg.getEliminado() && reg.getIDSala() == idSala)
        {
            reg.mostrar();
            cantidad++;
        }
    }
    fclose(p);
    if(cantidad == 0){
        cout << "No hay funciones en esa sala."<<endl;
    }
    system("pause");
}
void ArchivoFuncion::consultarPorFecha()
{
    Funcion reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL)
    {
        cout << "No hay registros."<<endl;
        system("pause");
        return;
    }
    system("cls");
    int dia;
    int mes;
    int anio;
    do {
        cout << "Dia: ";
        dia = leerEntero();
        if(dia < 1 || dia > 31) cout << "[ERROR] El dia debe estar entre 1 y 31." << endl;
    } while(dia < 1 || dia > 31);
    do {
        cout << "Mes: ";
        mes = leerEntero();
        if(mes < 1 || mes > 12) cout << "[ERROR] El mes debe estar entre 1 y 12." << endl;
    } while(mes < 1 || mes > 12);
    do {
        cout << "Anio: ";
        anio = leerEntero();
        if(anio < 1900 || anio > 2100) cout << "[ERROR] El anio debe estar entre 1900 y 2100." << endl;
    } while(anio < 1900 || anio > 2100);
    cout << endl;
    int cantidad = 0;
    while(fread(&reg, sizeof(Funcion), 1, p) == 1)
    {
        if(!reg.getEliminado()
           && reg.getFechaFuncion().getDia() == dia
           && reg.getFechaFuncion().getMes() == mes
           && reg.getFechaFuncion().getAnio() == anio)
        {
            reg.mostrar();
            cantidad++;
        }
    }
    fclose(p);
    if(cantidad == 0){
        cout << "No hay funciones en esa fecha."<<endl;
    }
    system("pause");
}
void ArchivoFuncion::listarPorPelicula(int idPelicula)
{
    Funcion reg;
    int cantidad = 0;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL) {
        cout << "No hay registros." << endl;
        return;
    }
    while(fread(&reg, sizeof(Funcion), 1, p) == 1)
    {
        if(!reg.getEliminado() && reg.getIDPelicula() == idPelicula)
        {
            reg.mostrar();
            cantidad++;
        }
    }
    fclose(p);
    if(cantidad == 0){
        cout << "No hay funciones para esa pelicula." << endl;
    }
}
bool ArchivoFuncion::venderAsiento(int idFuncion, int numeroAsiento, int capacidad)
{
    int pos = buscarPorID(idFuncion);
    if(pos == -1) return false;
    Funcion reg = leerRegistro(pos);
    if(reg.getEliminado()) return false;
    if(capacidad < 1 || capacidad > CAPACIDAD_MAXIMA) return false;
    if(numeroAsiento < 1 || numeroAsiento > capacidad) return false;
    if(reg.getAsientoOcupado(numeroAsiento)) return false;
    reg.setAsientoOcupado(numeroAsiento, true);
    reg.setAsientos(reg.getAsientosVendidos() + 1);
    return modificarRegistro(reg, pos);
}
bool ArchivoFuncion::liberarAsiento(int idFuncion, int numeroAsiento)
{
    int pos = buscarPorID(idFuncion);
    if(pos == -1) return false;
    Funcion reg = leerRegistro(pos);
    if(numeroAsiento < 1 || numeroAsiento > CAPACIDAD_MAXIMA) return false;
    if(!reg.getAsientoOcupado(numeroAsiento)) return false;
    reg.setAsientoOcupado(numeroAsiento, false);
    if(reg.getAsientosVendidos() > 0)
        reg.setAsientos(reg.getAsientosVendidos() - 1);
    return modificarRegistro(reg, pos);
}
int ArchivoFuncion::maxAsientoOcupadoPorSala(int idSala)
{
    Funcion reg;
    int maximo = 0;
    FILE *p = fopen(nombreArchivo, "rb");
    if(p == NULL) return 0;
    while(fread(&reg, sizeof(Funcion), 1, p) == 1)
    {
        if(!reg.getEliminado() && reg.getIDSala() == idSala)
        {
            for(int i = 1; i <= CAPACIDAD_MAXIMA; i++)
            {
                if(reg.getAsientoOcupado(i) && i > maximo)
                    maximo = i;
            }
        }
    }
    fclose(p);
    return maximo;
}
void ArchivoFuncion::listarPorVentas()
{
    Funcion reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL) {
        cout << "No hay registros." << endl;
        system("pause");
        return;
    }
    int cantidad = contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay funciones cargadas actualmente." << endl;
        fclose(p);
        return;
    }

    Funcion *v = new Funcion[cantidad];
    rewind(p);

    int i = 0;

    while(fread(&reg, sizeof(Funcion), 1, p) == 1){
        if (!reg.getEliminado()) v[i++] = reg;
    }
    fclose(p);
    if (i == 0) {
        cout << "No hay funciones cargadas actualmente." << endl;
        system("pause");
        delete[] v;
        return;
    }
    for (int j = 0; j < i - 1; j++){
        for(int k = 0; k < i - 1 - j; k++){
            if(v[k].getAsientosVendidos() < v[k + 1].getAsientosVendidos()) {
                Funcion aux = v[k];
                v[k] = v[k + 1];
                v[k + 1] = aux;
            }
        }
    }
    system("cls");
    for (int m = 0; m < i; m++) {
        v[m].mostrar();
    }
    system("pause");
    delete[] v;
}
