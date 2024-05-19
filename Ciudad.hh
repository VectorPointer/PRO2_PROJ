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

    /** @brief Lee el inventario de una ciudad

        \pre <em>cierto</em>
        \post Se leerá el número de productos que tiene la ciudad. Para cada producto se leerá su identificador, la cantidad que tiene y la cantidad que necesita. Se actualizará el peso y el volumen total de los productos almacenados.
    */
    void leer_inventario(const CjtProductos& prod);

    /** @brief Pone un producto en la ciudad

        \pre <em>cierto</em>
        \post Si la ciudad ya tiene el producto, se escribirá un mensaje de error. Si no lo tiene, se añadirá el producto al inventario de la ciudad y se actualizará el peso y el volumen total de los productos almacenados.
    */
    void poner_prod(int id_prod, pair<int, int> tengo_necesito, pair<int, int> peso_volumen);

    /** @brief Modifica un producto de la ciudad

        \pre <em>cierto</em>
        \post Si la ciudad no tiene el producto, se escribirá un mensaje de error. Si lo tiene, se modificará el producto del inventario de la ciudad y se actualizará el peso y el volumen total de los productos almacenados.
    */
    void modificar_prod(int id_prod, pair<int, int> tengo_necesito, pair<int, int> peso_volumen);

    /** @brief Quita un producto de la ciudad

        \pre <em>cierto</em>
        \post Si la ciudad no tiene el producto, se escribirá un mensaje de error. Si lo tiene, se eliminará el producto del inventario de la ciudad y se actualizará el peso y el volumen total de los productos almacenados.
    */
    void quitar_prod(int id_prod, pair<int, int> peso_volumen);

    /** @brief Comercia con otra ciudad

        \pre <em>Si cant > 0 compra, si cant < 0 vende. </em>
        \post Se leerá el número de productos que se quieren comprar y vender. Para cada producto se leerá su identificador y la cantidad que se quiere comprar y vender. Se actualizará el inventario de las dos ciudades y el peso y el volumen total de los productos almacenados.
    */
    void comprar_vender(int id_prod, int cant, pair<int, int> peso_volumen);

    /** @brief Comercia con otra ciudad

        \pre <em>cierto</em>
        \post Se leerá el número de productos que se quieren comerciar. Para cada producto se leerá su identificador y la cantidad que se quiere comerciar. Se actualizará el inventario de las dos ciudades y el peso y el volumen total de los productos almacenados.
    */
    void comerciar(Ciudad& c, const CjtProductos& prod);

    // Consultor

    /** @brief Consulta un producto de la ciudad

        \pre <em>cierto</em>
        \post Se leerá el identificador de un producto. Si la ciudad no tiene el producto se escribirá un mensaje de error. Si lo tiene, se escribirá la cantidad que tiene y la cantidad que necesita.
    */
    bool esta_prod(int id_prod) const;

    /** @brief Consulta un producto de la ciudad

        \pre <em>cierto</em>
        \post Se leerá el identificador de un producto. Si la ciudad no tiene el producto se escribirá un mensaje de error. Si lo tiene, se escribirá la cantidad que tiene y la cantidad que necesita.
    */
    void consultar_prod(int id_prod) const;

    /** @brief Escribe el peso y el volumen total de los productos almacenados

        \pre <em>cierto</em>
        \post Se escribirá el peso y el volumen total de los productos almacenados.
    */
    pair<int, int> tengo_necesito(int id_prod) const;

    // Escritura

    /** @brief Escribe el contenido de una ciudad

        \pre <em>cierto</em>
        \post Se escribirá el inventario de la ciudad, y el peso y el volumen total de los productos almacenados.
    */
    void escribir_ciudad() const;

    /** @brief Escribe el peso y el volumen total de los productos almacenados

        \pre <em>cierto</em>
        \post Se escribirá el peso y el volumen total de los productos almacenados.
    */
    void escribir_pv_total() const;
};
#endif