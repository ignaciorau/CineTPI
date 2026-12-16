#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <cstdlib>
#include "ArchivoPelicula.h"
#include "Genero.h"

using namespace std;

static void pasarMinusculas(const char* origen, char* destino)
{
    int i=0;
    while(origen[i]!='\0'){
        destino[i]=tolower((unsigned char)origen[i]);
        i++;
    }
    destino[i]='\0';
}

ArchivoPelicula::ArchivoPelicula(const char *nombre)
{
    strncpy(nombreArchivo,nombre,49);
    nombreArchivo[49]='\0';
}
Pelicula ArchivoPelicula::leerRegistro(int pos)
{
    Pelicula reg;
    FILE *p=fopen(nombreArchivo,"rb");
    if(p==NULL) return reg;
    fseek(p,pos*sizeof(Pelicula),SEEK_SET);
    fread(&reg, sizeof(Pelicula),1,p);
    fclose(p);
    return reg;
}
bool ArchivoPelicula::escribirRegistro(Pelicula reg)
{
    FILE *p=fopen(nombreArchivo,"ab");
    if(p==NULL) return false;
    bool ok=fwrite(&reg,sizeof(Pelicula),1,p)==1;
    fclose(p);
    return ok;
}
bool ArchivoPelicula::modificarRegistro(Pelicula reg, int pos)
{
    FILE *p=fopen(nombreArchivo,"rb+");
    if(p==NULL) return false;
    fseek(p,pos*sizeof(Pelicula), SEEK_SET);
    bool ok=fwrite(&reg, sizeof(Pelicula),1,p)==1;
    fclose(p);
    return ok;
}
int ArchivoPelicula::buscarPorID(int id)
{
    Pelicula reg;
    int pos=0;
    FILE *p=fopen(nombreArchivo,"rb");
    if(p==NULL) return -1;
    while(fread(&reg,sizeof(Pelicula),1,p)==1)
    {
        if(reg.getIDPelicula()==id)
        {
            fclose(p);
            return pos;
        }
        pos++;
    }
    fclose(p);
    return -1;
}
void ArchivoPelicula::alta()
{
    Pelicula reg;
    int id;

    do {
        cout << "ID pelicula: ";
        id = leerEntero();

        if(id <= 0) {
            cout << "[ERROR] El ID debe ser mayor a 0." << endl;
        } else if(buscarPorID(id) != -1) {
            cout << "[ERROR] Pelicula ya existente. Ingrese otro ID." << endl;
            id = 0;
        }
    } while(id <= 0);

    reg.cargar(id);

    if(escribirRegistro(reg))
    {
        cout<<"Pelicula guardada."<<endl;
    }
    else
    {
        cout <<"No se pudo guardar."<<endl;
    }
}
bool ArchivoPelicula::bajaLogica(int id)
{
    int pos=buscarPorID(id);
    if(pos==-1) return false;
    Pelicula reg=leerRegistro(pos);
    if(reg.getEliminado()) return false;
    reg.setEliminado(true);
    return modificarRegistro(reg,pos);
}
void ArchivoPelicula::listarTodos()
{
    Pelicula reg;
    int cantidad = 0;
    FILE *p =fopen(nombreArchivo,"rb");
    if(p==NULL)
    {
        cout <<"No hay registros."<<endl;
        system("pause");
        return;
    }
    while(fread(&reg, sizeof(Pelicula),1,p)==1)
    {
        if(!reg.getEliminado()){

         reg.mostrar();
         cantidad ++;
        }
    }
    fclose(p);
    if(cantidad ==0){
        cout << "No hay peliculas cargadas."<<endl;
    }
}

bool ArchivoPelicula::modificarPorId(int id){
    Pelicula reg;
    char titulo[50];
    int genero, duracion;
    int pos = buscarPorID(id);
    if (pos == -1) return false;
    reg = leerRegistro(pos);
    if (reg.getEliminado()) return false;

    do {
        cout << "Nuevo titulo: ";
        leerTexto(titulo, 50);
        if(strlen(titulo) == 0) cout << "[ERROR] El titulo no puede quedar vacio." << endl;
    } while(strlen(titulo) == 0);
    reg.setTitulo(titulo);
    cout << endl;
    Genero::mostrarGeneros();
    do {
        cout << "Nuevo ID genero: ";
        genero = leerEntero();
        if(genero < 1 || genero > 7) cout << "[ERROR] El genero debe estar entre 1 y 7." << endl;
    } while(genero < 1 || genero > 7);
    reg.setIDGenero(genero);
    do {
        cout << "Nueva duracion minutos: ";
        duracion = leerEntero();
        if(duracion <= 0 || duracion > 400) cout << "[ERROR] La duracion debe estar entre 1 y 400 minutos." << endl;
    } while(duracion <= 0 || duracion > 400);
    reg.setDuracionMinutos(duracion);
    cout << endl;
    return modificarRegistro(reg, pos);
}

void ArchivoPelicula::listarPorTitulo(){
    Pelicula reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == nullptr) {
        cout << "No hay registros." << endl;
        system("pause");
        return;
    }
    int cantidad = contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay peliculas cargadas actualmente." << endl;
        fclose(p);
        return;
    }

    Pelicula *v = new Pelicula[cantidad];
    rewind(p); /// devuelve el puntero al principio del archivo

    int i = 0;

    while(fread(&reg, sizeof(Pelicula), 1, p) == 1){
        if (!reg.getEliminado()) v[i++] = reg;
    }
    fclose(p);
    /// orden alfabetico
    for (int i = 0; i < cantidad - 1;i++){
        for(int j = 0; j < cantidad - 1 - i; j++){
            if(strcmp(v[j].getTitulo(), v[j + 1].getTitulo()) > 0) {
                Pelicula aux = v[j];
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

void ArchivoPelicula::listarPorDuracion()
{
    Pelicula reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == nullptr) {
        cout << "No hay registros." << endl;
        system("pause");
        return;
    }
    int cantidad = contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay peliculas cargadas actualmente." << endl;
        fclose(p);
        return;
    }

    Pelicula *v = new Pelicula[cantidad];
    rewind(p);

    int i = 0;

    while(fread(&reg, sizeof(Pelicula), 1, p) == 1){
        if (!reg.getEliminado()) v[i++] = reg;
    }
    fclose(p);
    for (int j = 0; j < cantidad - 1;j++){
        for(int k = 0; k < cantidad - 1 - j; k++){
            if(v[k].getDuracionMinutos() > v[k + 1].getDuracionMinutos()) {
                Pelicula aux = v[k];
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

void ArchivoPelicula::listarPorGenero()
{
    Pelicula reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == nullptr) {
        cout << "No hay registros." << endl;
        system("pause");
        return;
    }
    int cantidad = contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay peliculas cargadas actualmente." << endl;
        fclose(p);
        return;
    }

    Pelicula *v = new Pelicula[cantidad];
    rewind(p); /// devuelve el puntero al principio del archivo

    int i = 0;

    while(fread(&reg, sizeof(Pelicula), 1, p) == 1){
        if (!reg.getEliminado()) v[i++] = reg;
    }
    fclose(p);
    /// orden por genero
    for (int j = 0; j < cantidad - 1;j++){
        for(int k = 0; k < cantidad - 1 - j; k++){
                const char* gen1 = Genero::nombre(v[k].getIDGenero());
                const char* gen2 = Genero::nombre(v[k+1].getIDGenero());
                int cmp = strcmp(gen1, gen2);
                if(cmp > 0 || (cmp == 0 && strcmp(v[k].getTitulo(), v[k+1].getTitulo())>0)){
                    Pelicula aux = v[k];
                    v[k]=v[k+1];
                    v[k+1] = aux;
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

void ArchivoPelicula::consultarGenero(int idGenero)
{
    Pelicula reg;
    int encontrados = 0;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL)
    {
        cout << "No hay registros."<<endl;
        system("pause");
        return;
    }
    while(fread(&reg, sizeof(Pelicula), 1, p) == 1)
    {
        if(!reg.getEliminado() && reg.getIDGenero() == idGenero)
        {
            reg.mostrar();
            encontrados++;
        }
    }
    fclose(p);
    if(encontrados == 0){
        cout << "No se encontraron peliculas para ese genero."<<endl;
    }
}

void ArchivoPelicula::consultarTitulo(const char *texto)
{
    Pelicula reg;
    int encontrados = 0;
    char busqMin[50];
    char titMin[50];
    pasarMinusculas(texto, busqMin);
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == NULL)
    {
        cout << "No hay registros."<<endl;
        system("pause");
        return;
    }
    while(fread(&reg, sizeof(Pelicula), 1, p) == 1)
    {
        if(!reg.getEliminado())
        {
            pasarMinusculas(reg.getTitulo(), titMin);
            if(strstr(titMin, busqMin) != NULL)
            {
                reg.mostrar();
                encontrados++;
            }
        }
    }
    fclose(p);
    if(encontrados == 0){
        cout << "No se encontraron peliculas con ese titulo."<<endl;
    }
}

int ArchivoPelicula::contarRegistros() {
    Pelicula reg;
    int cantidad = 0;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == nullptr) return 0;
    while(fread(&reg, sizeof(Pelicula),1,p)==1)
    {
        if(!reg.getEliminado()){
         cantidad ++;
        }
    }
    fclose(p);
    return cantidad;
}

void ArchivoPelicula::peliPorGenero(){
    Pelicula reg;
    FILE *p = fopen(nombreArchivo, "rb");
    if (p == nullptr) {
        cout << "No hay registros." << endl;
        system("pause");
        return;
    }
    int cantidad = contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay peliculas cargadas actualmente." << endl;
        fclose(p);
        return;
    }

    Pelicula *v = new Pelicula[cantidad];
    rewind(p); /// devuelve el puntero al principio del archivo

    int i = 0;

    while(fread(&reg, sizeof(Pelicula), 1, p) == 1){
        if (!reg.getEliminado()) v[i++] = reg;
    }
    fclose(p);
    /// orden por genero
    for (int j = 0; j < cantidad - 1;j++){
        for(int k = 0; k < cantidad - 1 - j; k++){
            if(v[k].getIDGenero() > v[k + 1].getIDGenero()) {
                Pelicula aux = v[k];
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
