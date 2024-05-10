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
    map<int, pair<int, int>> inventario;    // id_prod, tengo, necesito
    int peso_total;
    int volumen_total;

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

    void poner_prod(int id_prod, pair<int, int> tengo_necesito, pair<int, int> peso_volumen);
    void modificar_prod(int id_prod, pair<int, int> tengo_necesito, pair<int, int> peso_volumen);
    void quitar_prod(int id_prod, pair<int, int> peso_volumen);

    // Si cant < 0 vende, si cant > 0 compra
    void comprar_vender(int id_prod, int cant, pair<int, int> peso_volumen);

    void comerciar(Ciudad& c, const CjtProductos& prod);

    // Consultor
    bool esta_prod(int id_prod) const;
    void consultar_prod(int id_prod) const;
    void escribir_ciudad() const;
    void escribir_pv_total() const;

    pair<int, int> tengo_necesito(int id_prod) const;
};
#endif