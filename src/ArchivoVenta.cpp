#include <iostream>
#include "ArchivoVenta.h"
#include "Funciones.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

using namespace std;

ArchivoVenta::ArchivoVenta(const char *nombre)
{
    strncpy(nombreArchivo,nombre,49);
    nombreArchivo[49]= '\0';
}
Venta ArchivoVenta::leerRegistro(int pos)
{
    Venta reg;
    FILE *p=fopen(nombreArchivo, "rb");
    if(p==NULL){
        return reg;
    }
    fseek(p,pos*sizeof(Venta),SEEK_SET);
    fread(&reg,sizeof(Venta),1,p);
    fclose(p);
    return reg;
}
bool ArchivoVenta::escribirRegistro(Venta reg)
{
    FILE *p=fopen(nombreArchivo, "ab");
    if(p==NULL){
        return false;
    }
    bool ok=fwrite(&reg,sizeof(Venta),1,p)==1;
    fclose(p);
    return ok;
}
bool ArchivoVenta::modificarRegistro(Venta reg, int pos)
{
    FILE *p=fopen(nombreArchivo, "rb+");
    if (p == nullptr) {
        return false;
    }
    fseek(p,pos*sizeof(Venta),SEEK_SET);
    bool ok=fwrite(&reg,sizeof(Venta),1,p)==1;
    fclose(p);
    return ok;
}
int ArchivoVenta::buscarPorID(int id)
{
    Venta reg;
    int pos=0;
    FILE *p=fopen(nombreArchivo, "rb");
    if(p==NULL){
        return -1;
    }
    while(fread(&reg,sizeof(Venta),1,p)==1){
        if(reg.getIDVenta()==id){
            fclose (p);
            return pos;
        }
        pos++;
    }
    fclose(p);
    return -1;
}
int ArchivoVenta::contarTodos()
{
    Venta reg;
    int cantidad=0;
    FILE *p=fopen(nombreArchivo, "rb");
    if(p==NULL){
        return 0;
    }
    while(fread(&reg,sizeof(Venta),1,p)==1){
        cantidad++;
    }
    fclose(p);
    return cantidad;
}
int ArchivoVenta::leerTodos(Venta *destino, int maximo)
{
    int cantidad = 0;
    FILE *p = fopen(nombreArchivo, "rb");
    if(p == NULL)
    {
        return 0;
    }
    while(cantidad < maximo && fread(&destino[cantidad], sizeof(Venta), 1, p) == 1)
    {
        cantidad++;
    }
    fclose(p);
    return cantidad;
}
void ArchivoVenta::alta()
{
    Venta reg;
    int id;

    do {
        cout << "ID venta: ";
        id = leerEntero();

        if(id <= 0) {
            cout << "[ERROR] El ID debe ser mayor a 0." << endl;
        } else if(buscarPorID(id) != -1) {
            cout << "[ERROR] Venta ya existente. Ingrese otro ID." << endl;
            id = 0;
        }
    } while(id <= 0);

    reg.setIDVenta(id);
    reg.setEliminado(false);

    if(escribirRegistro(reg)){
        cout << "Venta guardada."<<endl;
    } else
    {
        cout << "No se pudo guardar la venta."<<endl;
    }
}
bool ArchivoVenta::bajaLogica(int id)
{
    int pos=buscarPorID(id);
    if(pos==-1){
        return false;
    }
    Venta reg = leerRegistro(pos);
    if(reg.getEliminado()) return false;
    reg.setEliminado(true);
    return modificarRegistro(reg, pos);
}
void ArchivoVenta::listarTodos()
{
    Venta reg;
    FILE *p=fopen(nombreArchivo, "rb");
    if(p==NULL){
        cout << "No hay registros."<<endl;
        system("pause");
        return;
    }
    while(fread(&reg,sizeof(Venta),1,p)==1){
        if(!reg.getEliminado()){
            reg.mostrar();
        }
    }
    fclose(p);
}
void ArchivoVenta::listarPorMonto()
{
    Venta reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL) {
        cout << "No hay registros." << endl;
        system("pause");
        return;
    }
    int cantidad = contarTodos();
    if (cantidad <= 0) {
        cout << "No hay ventas cargadas actualmente." << endl;
        fclose(p);
        system("pause");
        return;
    }

    Venta *v = new Venta[cantidad];
    rewind(p); /// devuelve el puntero al principio del archivo

    int i = 0;

    while(fread(&reg, sizeof(Venta), 1, p) == 1){
        if (!reg.getEliminado()) v[i++] = reg;
    }
    fclose(p);
    if (i == 0) {
        cout << "No hay ventas cargadas actualmente." << endl;
        system("pause");
        delete[] v;
        return;
    }
    /// orden por monto de menor a mayor
    for (int j = 0; j < i - 1; j++){
        for(int k = 0; k < i - 1 - j; k++){
            if(v[k].getPrecio() > v[k + 1].getPrecio()) {
                Venta aux = v[k];
                v[k] = v[k + 1];
                v[k + 1] = aux;
            }
        }
    }
    system("cls");
    cout << "LISTADOS DE VENTAS POR MONTO" << endl;
    cout << "ID\tFUNCION\tASIENTO\tMONTO" << endl;
    for (int m = 0; m < i; m++) {
        cout << v[m].getIDVenta() << "\t" << v[m].getIDFuncion() << "\t" 
            << nombreAsiento(v[m].getAsiento()) << "\t$" << v[m].getPrecio() << endl;
    }
    system("pause");
    delete[] v;
}
void ArchivoVenta::consultarPorFuncion()
{
    Venta reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL)
    {
        cout << "No hay registros."<<endl;
        system("pause");
        return;
    }
    system("cls");
    int idFuncion;
    cout << "ID funcion a consultar: ";
    idFuncion = leerEntero();
    cout << endl;
    int cantidad = 0;
    while(fread(&reg, sizeof(Venta), 1, p) == 1)
    {
        if(!reg.getEliminado() && reg.getIDFuncion() == idFuncion)
        {
            reg.mostrar();
            cantidad++;
        }
    }
    fclose(p);
    if(cantidad == 0){
        cout << "No hay ventas para esa funcion."<<endl;
    }
    system("pause");
}
