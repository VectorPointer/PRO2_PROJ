/** @file Ciudad.hh
    @brief Especificación de la clase Ciudad 
*/

#ifndef _CIUDAD_HH_
#define _CIUDAD_HH_

#include "CjtProductos.hh"
#include <iostream>
#include <map>
#include <utility>
using namespace std;


/**
    Las ciudades comercian entre ellas a través del río con unos productos
    que tienen un identificador numérico que va desde 1 a un cierto valor máximo. Los
    atributos de un producto son su peso y volumen  
*/

class Ciudad 
{
private:
    map<uint, pair<uint, uint>> inventario;    // id_prod, tengo, necesito
    uint peso_total;
    uint volumen_total;

public:
    // Constructor

    /** @brief Creadora por defecto.

        Se ejecuta automáticamente al declarar una ciudad.
        \pre <em>cierto</em>
        \post El resultado es una ciudad no inicializada
    */
    Ciudad();

    // Modificador
    void leer_inventario(const CjtProductos& prod);

    void poner_prod(uint id_prod, pair<uint, uint> tengo_necesito, pair<uint, uint> peso_volumen);
    void modificar_prod(uint id_prod, pair<uint, uint> tengo_necesito, pair<uint, uint> peso_volumen);
    void quitar_prod(uint id_prod, pair<uint, uint> peso_volumen);

    // Si cant < 0 vende, si cant > 0 compra
    void comprar_vender(uint id_prod, int cant, pair<uint, uint> peso_volumen);

    void comerciar(Ciudad& c, const CjtProductos& prod);

    // Consultor
    bool esta_prod(uint id_prod) const;
    void consultar_prod(uint id_prod) const;
    void escribir_ciudad() const;
    void escribir_pv_total() const;

    pair<uint, uint> tengo_necesito(uint id_prod) const;
};
#endif