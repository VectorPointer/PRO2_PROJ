/** @file Barco.hh
    @brief Especificación de la clase Barco 
*/

#ifndef _BARCO_HH_
#define _BARCO_HH_

#include "CjtProductos.hh"
#include <iostream>
#include <list>

using namespace std;

class Barco
{
private:
    pair<int, int> comprar;     // id, cant
    pair<int, int> vender;      // id, cant
    list<string> viajes;

public:
    // Constructor

    /** @brief Creadora por defecto.

        Se ejecuta automáticamente al declarar un barco.
        \pre <em>cierto</em>
        \post El resultado es un barco no inicializado
    */
    Barco();

    // Consultor

    /** @brief Escribe el barco
        \pre <em>cierto</em>
        \post Se el identificador del producto que quiere comprar y la cantidad de productos que tiene.
        Se el identificador del producto que quiere vender y la cantidad de productos que tiene.
        Se escribirá la lista de viajes que ha realizado el barco.
    */
    void escribir_barco() const;

    /** @brief Devuelve el identificador del producto que quiere comprar
        \pre <em>cierto</em>
        \post Se devolverá el identificador del producto que quiere comprar.
    */
    int id_comprar() const;

    /** @brief Devuelve la cantidad de productos que quiere comprar
        \pre <em>cierto</em>
        \post Se devolverá la cantidad de productos que quiere comprar.
    */
    int c_comprar() const;

    /** @brief Devuelve el identificador del producto que quiere vender
        \pre <em>cierto</em>
        \post Se devolverá el identificador del producto que quiere vender.
    */
    int id_vender() const;

    /** @brief Devuelve la cantidad de productos que quiere vender
        \pre <em>cierto</em>
        \post Se devolverá la cantidad de productos que quiere vender.
    */
    int c_vender() const;

    /** @brief Devuelve el número de viajes que ha realizado el barco
        \pre <em>cierto</em>
        \post Se devolverá el número de viajes que ha realizado el barco.
    */
    int v_size() const;

    // Modificador

    /** @brief Modifica el barco
        \pre <em>cierto</em>
        \post Se leerá el identificador del producto que quiere comprar y la cantidad de productos que tiene.
        Se leerá el identificador del producto que quiere vender y la cantidad de productos que tiene.
        Se modificará el barco.
    */
    void modificar_barco(pair<int, int> comprar, pair<int, int> vender, const CjtProductos& prod);

    /** @brief Añade un viaje al barco
        \pre <em>cierto</em>
        \post Se leerá el identificador de una ciudad. Si la ciudad no existe se escribirá un mensaje de error. Si la ciudad existe, se añadirá el viaje al barco.
    */
    void comp(int cant);

    /** @brief Añade un viaje al barco
        \pre <em>cierto</em>
        \post Se leerá el identificador de una ciudad. Si la ciudad no existe se escribirá un mensaje de error. Si la ciudad existe, se añadirá el viaje al barco.
    */
    void vend(int cant);

    /** @brief Añade un viaje al barco
        \pre <em>cierto</em>
        \post Se leerá el identificador de una ciudad. Si la ciudad no existe se escribirá un mensaje de error. Si la ciudad existe, se añadirá el viaje al barco.
    */
    void viajar(string id_ciudad);

    /** @brief Elimina todos los viajes del barco
        \pre <em>cierto</em>
        \post Se eliminarán todos los viajes del barco.
    */
    void eliminar_viajes();
};

#endif