#include "Informes.h"
#include <iostream>
#include <cstdlib>
#include "Funciones.h"
#include "Fecha.h"
#include "Venta.h"
#include "Pelicula.h"
#include "Sala.h"
#include "Funcion.h"
#include "ArchivoPelicula.h"
#include "ArchivoSala.h"
#include "ArchivoFuncion.h"
#include "ArchivoVenta.h"
#include "Genero.h"
using namespace std;

static int valorFecha(Fecha f)
{
    return f.getAnio() * 10000 + f.getMes() * 100 + f.getDia();
}

static bool fechaEnRango(Fecha f, Fecha desde, Fecha hasta)
{
    return valorFecha(f) >= valorFecha(desde) && valorFecha(f) <= valorFecha(hasta);
}

static void mostrarFechaCorta(Fecha f)
{
    if(f.getDia() < 10) cout << "0";
    cout << f.getDia() << "/";
    if(f.getMes() < 10) cout << "0";
    cout << f.getMes() << "/" << f.getAnio();
}

static bool pedirRango(Fecha &desde, Fecha &hasta)
{
    cout << "\nFecha desde:" << endl;
    desde.cargar();

    cout << "\nFecha hasta:" << endl;
    hasta.cargar();

    if(valorFecha(desde) > valorFecha(hasta))
    {
        cout << "\n[ERROR] La fecha desde no puede ser mayor." << endl;
        system("pause");
        return false;
    }

    return true;
}

static void recaudacionPorPelicula(ArchivoPelicula &arcPeli, ArchivoVenta &arcVentas, Fecha desde, Fecha hasta)
{
    int total = arcVentas.contarTodos();
    if(total <= 0)
    {
        cout << "No hay ventas cargadas." << endl;
        return;
    }

    Venta *ventas = new Venta[total];
    int leidas = arcVentas.leerTodos(ventas, total);

    int *ids = new int[total];
    int *entradas = new int[total];
    float *recaudaciones = new float[total];
    int usados = 0;

    for(int i = 0; i < leidas; i++)
    {
        if(ventas[i].getEliminado()) continue;
        if(!fechaEnRango(ventas[i].getFechaFuncion(), desde, hasta)) continue;

        int j = 0;
        while(j < usados && ids[j] != ventas[i].getIDPelicula()) j++;

        if(j == usados)
        {
            ids[usados] = ventas[i].getIDPelicula();
            entradas[usados] = 1;
            recaudaciones[usados] = ventas[i].getPrecio();
            usados++;
        }
        else
        {
            entradas[j]++;
            recaudaciones[j] += ventas[i].getPrecio();
        }
    }

    delete[] ventas;

    if(usados == 0)
    {
        cout << "No hay ventas en ese rango de fechas." << endl;
        delete[] ids;
        delete[] entradas;
        delete[] recaudaciones;
        return;
    }

    for(int i = 0; i < usados - 1; i++)
    {
        for(int j = 0; j < usados - 1 - i; j++)
        {
            if(recaudaciones[j] < recaudaciones[j + 1])
            {
                float auxRecaudacion = recaudaciones[j];
                recaudaciones[j] = recaudaciones[j + 1];
                recaudaciones[j + 1] = auxRecaudacion;

                int auxEntradas = entradas[j];
                entradas[j] = entradas[j + 1];
                entradas[j + 1] = auxEntradas;

                int auxId = ids[j];
                ids[j] = ids[j + 1];
                ids[j + 1] = auxId;
            }
        }
    }

    cout << "\nRECAUDACION POR PELICULA ENTRE ";
    mostrarFechaCorta(desde);
    cout << " AL ";
    mostrarFechaCorta(hasta);
    cout << endl;

    bool omitidas = false;
    for(int i = 0; i < usados; i++)
    {
        if(arcPeli.buscarPorID(ids[i]) == -1) omitidas = true;
    }
    if(omitidas) cout << "[AVISO] Se omitieron ventas con pelicula inexistente." << endl;

    cout << "TITULO\tGENERO\tTOTAL\tENTRADAS" << endl;

    int totalEntradas = 0;
    float totalRecaudado = 0;

    for(int i = 0; i < usados; i++)
    {
        int posPeli = arcPeli.buscarPorID(ids[i]);
        if(posPeli == -1) continue;

        Pelicula peli = arcPeli.leerRegistro(posPeli);

        cout << peli.getTitulo() << "\t" << Genero::nombre(peli.getIDGenero())
             << "\t$ " << recaudaciones[i] << "\t" << entradas[i] << endl;

        totalEntradas += entradas[i];
        totalRecaudado += recaudaciones[i];
    }

    cout << "TOTAL\t\t$ " << totalRecaudado << "\t" << totalEntradas << endl;

    delete[] ids;
    delete[] entradas;
    delete[] recaudaciones;
}

static void recaudacionPorSala(ArchivoSala &arcSala, ArchivoVenta &arcVentas, Fecha desde, Fecha hasta)
{
    int total = arcVentas.contarTodos();
    if(total <= 0)
    {
        cout << "No hay ventas cargadas." << endl;
        return;
    }

    Venta *ventas = new Venta[total];
    int leidas = arcVentas.leerTodos(ventas, total);

    int *ids = new int[total];
    int *entradas = new int[total];
    float *recaudaciones = new float[total];
    int usados = 0;

    for(int i = 0; i < leidas; i++)
    {
        if(ventas[i].getEliminado()) continue;
        if(!fechaEnRango(ventas[i].getFechaFuncion(), desde, hasta)) continue;

        int j = 0;
        while(j < usados && ids[j] != ventas[i].getIDSala()) j++;

        if(j == usados)
        {
            ids[usados] = ventas[i].getIDSala();
            entradas[usados] = 1;
            recaudaciones[usados] = ventas[i].getPrecio();
            usados++;
        }
        else
        {
            entradas[j]++;
            recaudaciones[j] += ventas[i].getPrecio();
        }
    }

    delete[] ventas;

    if(usados == 0)
    {
        cout << "No hay ventas en ese rango de fechas." << endl;
        delete[] ids;
        delete[] entradas;
        delete[] recaudaciones;
        return;
    }

    for(int i = 0; i < usados - 1; i++)
    {
        for(int j = 0; j < usados - 1 - i; j++)
        {
            if(recaudaciones[j] < recaudaciones[j + 1])
            {
                float auxRecaudacion = recaudaciones[j];
                recaudaciones[j] = recaudaciones[j + 1];
                recaudaciones[j + 1] = auxRecaudacion;

                int auxEntradas = entradas[j];
                entradas[j] = entradas[j + 1];
                entradas[j + 1] = auxEntradas;

                int auxId = ids[j];
                ids[j] = ids[j + 1];
                ids[j + 1] = auxId;
            }
        }
    }

    cout << "\nRECAUDACION POR SALA ENTRE ";
    mostrarFechaCorta(desde);
    cout << " AL ";
    mostrarFechaCorta(hasta);
    cout << endl;

    bool omitidas = false;
    for(int i = 0; i < usados; i++)
    {
        if(arcSala.buscarPorID(ids[i]) == -1) omitidas = true;
    }
    if(omitidas) cout << "[AVISO] Se omitieron ventas con sala inexistente." << endl;

    cout << "SALA\tTIPO\tTOTAL\tENTRADAS" << endl;

    int totalEntradas = 0;
    float totalRecaudado = 0;

    for(int i = 0; i < usados; i++)
    {
        int posSala = arcSala.buscarPorID(ids[i]);
        if(posSala == -1) continue;

        Sala sala = arcSala.leerRegistro(posSala);

        cout << sala.getIDSala() << "\t" << nombreTipoSala(sala.getIDTipo())
             << "\t$ " << recaudaciones[i] << "\t" << entradas[i] << endl;

        totalEntradas += entradas[i];
        totalRecaudado += recaudaciones[i];
    }

    cout << "TOTAL\t\t$ " << totalRecaudado << "\t" << totalEntradas << endl;

    delete[] ids;
    delete[] entradas;
    delete[] recaudaciones;
}

static void entradasPorGenero(ArchivoVenta &arcVentas, Fecha desde, Fecha hasta)
{
    int total = arcVentas.contarTodos();
    if(total <= 0)
    {
        cout << "No hay ventas cargadas." << endl;
        return;
    }

    Venta *ventas = new Venta[total];
    int leidas = arcVentas.leerTodos(ventas, total);

    int cantidades[7] = {0};

    for(int i = 0; i < leidas; i++)
    {
        if(ventas[i].getEliminado()) continue;
        if(!fechaEnRango(ventas[i].getFechaFuncion(), desde, hasta)) continue;

        int genero = ventas[i].getIDGenero();
        if(genero >= 1 && genero <= 7)
            cantidades[genero - 1]++;
    }

    delete[] ventas;

    cout << "\nENTRADAS VENDIDAS POR GENERO ENTRE ";
    mostrarFechaCorta(desde);
    cout << " AL ";
    mostrarFechaCorta(hasta);
    cout << endl;

    int totalEntradas = 0;

    for(int i = 0; i < 7; i++)
    {
        totalEntradas += cantidades[i];
    }

    if(totalEntradas == 0)
    {
        cout << "No hay ventas en ese rango de fechas." << endl;
        return;
    }

    int orden[7] = {1, 2, 3, 4, 5, 6, 7};

    for(int i = 0; i < 6; i++)
    {
        for(int j = 0; j < 6 - i; j++)
        {
            if(cantidades[orden[j] - 1] < cantidades[orden[j + 1] - 1])
            {
                int aux = orden[j];
                orden[j] = orden[j + 1];
                orden[j + 1] = aux;
            }
        }
    }

    cout << "GENERO\tCANTIDAD" << endl;

    for(int i = 0; i < 7; i++)
    {
        int genero = orden[i];
        cout << Genero::nombre(genero) << "\t" << cantidades[genero - 1] << endl;
    }

    cout << "TOTAL\t" << totalEntradas << endl;
}

static void ocupacionPorFuncion(ArchivoPelicula &arcPeli, ArchivoSala &arcSala, ArchivoFuncion &arcFuncion)
{
    int total = arcFuncion.contarTodos();
    if(total <= 0)
    {
        cout << "No hay funciones cargadas." << endl;
        return;
    }

    int *ids = new int[total];
    int *idsPeli = new int[total];
    Fecha *fechas = new Fecha[total];
    int *vendidos = new int[total];
    int *capacidades = new int[total];
    int *porcentajes = new int[total];
    int usados = 0;
    bool omitidas = false;

    for(int i = 0; i < total; i++)
    {
        Funcion funcion = arcFuncion.leerRegistro(i);
        if(funcion.getEliminado()) continue;

        int posSala = arcSala.buscarPorID(funcion.getIDSala());
        if(posSala == -1)
        {
            omitidas = true;
            continue;
        }
        Sala sala = arcSala.leerRegistro(posSala);
        if(sala.getEliminado())
        {
            omitidas = true;
            continue;
        }

        int posPeli = arcPeli.buscarPorID(funcion.getIDPelicula());
        if(posPeli == -1)
        {
            omitidas = true;
            continue;
        }
        Pelicula peli = arcPeli.leerRegistro(posPeli);
        if(peli.getEliminado())
        {
            omitidas = true;
            continue;
        }

        int capacidad = sala.getCapacidad();
        int vendidosFuncion = funcion.getAsientosVendidos();

        ids[usados] = funcion.getIDFuncion();
        idsPeli[usados] = funcion.getIDPelicula();
        fechas[usados] = funcion.getFechaFuncion();
        vendidos[usados] = vendidosFuncion;
        capacidades[usados] = capacidad;
        porcentajes[usados] = (capacidad > 0) ? (vendidosFuncion * 100) / capacidad : 0;
        usados++;
    }

    if(usados == 0)
    {
        cout << "No hay funciones cargadas." << endl;
        delete[] ids;
        delete[] idsPeli;
        delete[] fechas;
        delete[] vendidos;
        delete[] capacidades;
        delete[] porcentajes;
        return;
    }

    for(int i = 0; i < usados - 1; i++)
    {
        for(int j = 0; j < usados - 1 - i; j++)
        {
            if(porcentajes[j] < porcentajes[j + 1])
            {
                int auxPorcentaje = porcentajes[j];
                porcentajes[j] = porcentajes[j + 1];
                porcentajes[j + 1] = auxPorcentaje;

                int auxId = ids[j];
                ids[j] = ids[j + 1];
                ids[j + 1] = auxId;

                int auxPeli = idsPeli[j];
                idsPeli[j] = idsPeli[j + 1];
                idsPeli[j + 1] = auxPeli;

                Fecha auxFecha = fechas[j];
                fechas[j] = fechas[j + 1];
                fechas[j + 1] = auxFecha;

                int auxVendidos = vendidos[j];
                vendidos[j] = vendidos[j + 1];
                vendidos[j + 1] = auxVendidos;

                int auxCapacidad = capacidades[j];
                capacidades[j] = capacidades[j + 1];
                capacidades[j + 1] = auxCapacidad;
            }
        }
    }

    cout << "\nOCUPACION DE FUNCIONES" << endl;

    if(omitidas) cout << "[AVISO] Se omitieron funciones con pelicula o sala dada de baja." << endl;

    cout << "FUNCION\tPELICULA\tFECHA\t\tVENDIDOS / CAPACIDAD" << endl;

    for(int i = 0; i < usados; i++)
    {
        int posPeli = arcPeli.buscarPorID(idsPeli[i]);
        Pelicula peli = arcPeli.leerRegistro(posPeli);

        cout << ids[i] << "\t" << peli.getTitulo() << "\t";
        mostrarFechaCorta(fechas[i]);
        cout << "\t\t" << vendidos[i] << " / " << capacidades[i] << endl;
    }

    delete[] ids;
    delete[] idsPeli;
    delete[] fechas;
    delete[] vendidos;
    delete[] capacidades;
    delete[] porcentajes;
}

void menuInformes(ArchivoPelicula &arcPeli, ArchivoSala &arcSala, ArchivoFuncion &arcFuncion, ArchivoVenta &arcVentas)
{
    int opc;
    do
    {
        system("cls");
        cout << "        MENU INFORMES        " << endl;
        cout << "--------------------------------" << endl;
        cout << "1 - RECAUDACION TOTAL POR PELICULA" << endl;
        cout << "2 - RECAUDACION TOTAL POR SALA" << endl;
        cout << "3 - ENTRADAS VENDIDAS POR GENERO" << endl;
        cout << "4 - OCUPACION DE CADA FUNCION" << endl;
        cout << "--------------------------------" << endl;
        cout << "0 - VOLVER" << endl;
        cout << "Opcion: ";
        opc = leerEntero();

        switch(opc)
        {
        case 1:
        {
            system("cls");
            Fecha desde, hasta;
            if(pedirRango(desde, hasta))
            {
                system("cls");
                recaudacionPorPelicula(arcPeli, arcVentas, desde, hasta);
                system("pause");
            }
            break;
        }
        case 2:
        {
            system("cls");
            Fecha desde, hasta;
            if(pedirRango(desde, hasta))
            {
                system("cls");
                recaudacionPorSala(arcSala, arcVentas, desde, hasta);
                system("pause");
            }
            break;
        }
        case 3:
        {
            system("cls");
            Fecha desde, hasta;
            if(pedirRango(desde, hasta))
            {
                system("cls");
                entradasPorGenero(arcVentas, desde, hasta);
                system("pause");
            }
            break;
        }
        case 4:
            system("cls");
            ocupacionPorFuncion(arcPeli, arcSala, arcFuncion);
            system("pause");
            break;
        case 0:
            break;
        default:
            cout << "Opcion invalida." << endl;
            system("pause");
            break;
        }
    } while(opc != 0);
}
