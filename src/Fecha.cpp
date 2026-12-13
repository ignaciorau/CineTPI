#include <iostream>
#include <cstdio>
#include <cstring>
#include "Fecha.h"
#include "Funciones.h"
using namespace std;

Fecha::Fecha()
{
    dia=1;
    mes=1;
    anio=2000;
    horaFuncion=0;
}

int Fecha::getDia()
{
    return dia;
}
int Fecha::getMes()
{
    return mes;
}
int Fecha::getAnio()
{
    return anio;
}
int Fecha::getHoraFuncion()
{
    return horaFuncion;
}
void Fecha::setDia(int valor)
{
    dia= valor;
}
void Fecha::setMes(int valor)
{
    mes= valor;
}
void Fecha::setAnio(int valor)
{
    anio=valor;
}
void Fecha::setHoraFuncion(int valor)
{
    horaFuncion=valor;
}
bool Fecha::esAnterior(Fecha otra)
{
    if(anio != otra.getAnio()) return anio < otra.getAnio();
    if(mes != otra.getMes()) return mes < otra.getMes();
    if(dia != otra.getDia()) return dia < otra.getDia();
    return horaFuncion < otra.getHoraFuncion();
}
static int diasDelMes(int mes, int anio)
{
    switch(mes)
    {
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    case 2:
        if((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0) /// bisiesto
            return 29;
        return 28;
    default:
        return 31;
    }
}
void Fecha::cargar()
{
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
        if(anio < 2000 || anio > 2027) cout << "[ERROR] El anio debe estar entre 2000 y 2027." << endl;
    } while(anio < 2000 || anio > 2027);

    while(dia > diasDelMes(mes, anio))
    {
        cout << "[ERROR] El mes " << mes << " tiene " << diasDelMes(mes, anio) << " dias." << endl;
        do {
            cout << "Dia: ";
            dia = leerEntero();
            if(dia < 1 || dia > 31) cout << "[ERROR] El dia debe estar entre 1 y 31." << endl;
        } while(dia < 1 || dia > 31);
    }
}
void Fecha::mostrar()
{
    cout <<dia<<"/"<<mes<<"/"<<anio<<"\t"<<horaFuncion<<" hs";
}
