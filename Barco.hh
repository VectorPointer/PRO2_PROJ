/** @file Barco.hh
    @brief Especificación de la clase Barco 
*/

#ifndef _BARCO_HH_
#define _BARCO_HH_

#include "CjtProductos.hh"
#include <iostream>
#include <list>
#include <string>

using namespace std;

class Barco
{
private:
    pair<int, int> comprar;     // id, cant
    pair<int, int> vender;      // id, cant
    list<string> viajes;

public:
    // Constructor
    Barco();

    // Consultor
    void escribir_barco() const;
    int id_comprar() const;
    int c_comprar() const;
    int id_vender() const;
    int c_vender() const;
    int v_size() const;
    list<string> consultar_viajes() const;

    // Modificador
    void modificar_barco(pair<int, int> comprar, pair<int, int> vender, const CjtProductos& prod);
    void comp(int cant);
    void vend(int cant);
    void viajar(string id_ciudad);
    void eliminar_viajes();
};

#endif