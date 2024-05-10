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
    pair<uint, uint> comprar;     // id, cant
    pair<uint, uint> vender;      // id, cant
    list<string> viajes;

public:
    // Constructor
    Barco();

    // Consultor
    void escribir_barco() const;
    uint id_comprar() const;
    uint c_comprar() const;
    uint id_vender() const;
    uint c_vender() const;
    uint v_size() const;
    list<string> consultar_viajes() const;

    // Modificador
    void modificar_barco(pair<uint, uint> comprar, pair<uint, uint> vender, const CjtProductos& prod);
    void comp(uint cant);
    void vend(uint cant);
    void viajar(string id_ciudad);
    void eliminar_viajes();
};

#endif