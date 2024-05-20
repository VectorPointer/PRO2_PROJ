/** @file Cuenca.hh
    @brief Especificación de la clase Cuenca 
*/

#ifndef _CUENCA_HH_
#define _CUENCA_HH_

#include "BinTree.hh"
#include "CjtProductos.hh"
#include "Ciudad.hh"
#include "Barco.hh"

#endif


/** @class Cuenca
    @brief Representa una Cuenca ciudades como nodo y rios que las conectan

    Puede contener como maximo dos alfuentes, izquierda y derecha.
    Tiene la estructura de arbol binario. 
 */

class Cuenca
{
private:
    BinTree<string> rio;    // id_ciudad
    map<string, Ciudad> cjtCiudades;

    /** @brief Comercia entre el barco y una ciudad
        \pre <em>cierto</em>
        \post Se leerá un par de enteros que representan la cantidad de productos que se quieren comprar o vender. Si se puede comerciar, se actualizará el inventario de la ciudad y del barco.
    */
    void barco_comercia(Barco& b, pair<int, int> tengo_necesito, bool comp_vend);

    /** @brief Comercia entre una ciudad y el barco
        \pre <em>cierto</em>
        \post Se leerá un par de enteros que representan la cantidad de productos que se quieren comerciar. Si se puede comerciar, se actualizará el inventario de la ciudad.
    */
    void ciudad_comercia(Ciudad& c, int id, int& cant, const CjtProductos& prod, bool comprar_vender);

    /** @brief Calcula la ruta que debe seguir el barco
        \pre <em>cierto</em>
        \post Se leerá el arbol que representa el rio. Se calculará la ruta que debe seguir el barco para comerciar con todas las ciudades del rio.
    */
    void lr(BinTree<string>& t);

    /** @brief Funcion auxiliar de redistribuir
        \pre <em>cierto</em>
        \post 
    */
    void red(const BinTree<string>& t, const CjtProductos& prod, Ciudad& c);

    /** @brief Calcula la ruta que debe seguir el barco en la funcion hacer viaje
        \pre <em>cierto</em>
        \post Se leerá el arbol que representa el rio. 
        Se calculará la ruta que debe seguir el barco para comprar y vender el mayor número posible de productos.
    */
    void calcular_ruta(Barco& b, const BinTree<string>& t, list<map<string, Ciudad>::iterator>& l, int& p_sold_out, int& p_nodo, bool& vende);

public:
    // Constructor
    Cuenca();

    // Consultor

    /** @brief Escribe el contenido de una ciudad
        \pre <em>cierto</em>
        \post Se leerá el identificador de una ciudad. Si la ciudad no existe
        se escribirá un mensaje de error. Si la ciudad existe, se escribirá su inventario, y el
        peso y el volumen total de los prod almacenados.
    */
    void escribir_ciudad(string id_ciudad) const;

    /** @brief Escribe el peso y el volumen total de un producto almacenado en una ciudad
        \pre <em>cierto</em>
        \post Se escribirá el peso y el volumen total del producto.
    */
    void consultar_prod(string id_ciudad, int id_prod, const CjtProductos& prod) const;

    // Modificador

    /** @brief Lee el rio y las ciudades que lo conforman
        \pre <em>cierto</em>
        \post Se leerá la estructura del rio y las ciudades que lo conforman.
    */
    void leer_rio();

    /** @brief Lee el inventario de una ciudad
        \pre <em>cierto</em>
        \post Se leerá el inventario de una ciudad.
    */
    void leer_inventario(string id_ciudad, const CjtProductos& prod);

    /** @brief Lee el inventario de varias ciudades
        \pre <em>cierto</em>
        \post Se leerá el inventario de varias ciudades.
    */
    void leer_inventarios(const CjtProductos& prod);

    /** @brief Añade un producto a la ciudad
        \pre <em>El número de unidades necesitadas siempre ha de ser mayor que 0.</em>
        \post Se leerá el identificador de una ciudad, de un producto y las
        unidades que tiene y que quiere. Si el producto no existe escribe un mensaje de
        error. Si la ciudad no existe, escribe un mensaje de error. Si el producto ya está en
        el inventario de la ciudad, escribe un mensaje de error. Si no hay errores, los datos
        de ese producto se añaden a la ciudad, modificándose el peso y el volumen total si
        hace falta. Se escribe el peso y el volumen total.
    */
    void poner_prod(string id_ciudad, int id_prod, pair<int, int> tengo_necesito, const CjtProductos& prod);

    /** @brief Modifica un producto de la ciudad
        \pre <em>El número de unidades necesitadas siempre ha de ser mayor que 0.</em>
        \post Se leerá el identificador de una ciudad, de un producto y las
        unidades que tiene y que quiere. Si el producto no existe escribe un mensaje de
        error. Si la ciudad no existe, escribe un mensaje de error. Si el producto no está en
        el inventario de la ciudad, escribe un mensaje de error. Si no hay errores, los datos
        de ese producto se modificarán en la ciudad, modificándose el peso y el volumen total
        si hace falta. Se escribe el peso y el volumen total.
    */
    void modificar_prod(string id_ciudad, int id_prod, pair<int, int> tengo_necesito, const CjtProductos& prod);

    /** @brief Quita un producto de la ciudad
        \pre <em>cierto</em>
        \post Se leerá el identificador de una ciudad y de un producto. Si el producto
        no existe escribe un mensaje de error. Si la ciudad no existe, escribe un mensaje de
        error. Si el producto no está en el inventario de la ciudad, escribe un mensaje de
        error. Si no hay errores, los datos de ese producto se eliminarán de la ciudad,
        modificándose el peso y el volumen total si hace falta. Se escribe el peso y el volumen
        total.
    */
    void quitar_prod(string id_ciudad, int id_prod, const CjtProductos& prod);

    /** @brief Comercia entre dos ciudades
        \pre <em>cierto</em>
        \post Se leerá el identificador de dos ciudades. Si alguna de las dos ciudades
        no existe, se escribirá un mensaje de error. Si no hay errores, se leerá el número de
        productos que se quieren comerciar. Para cada producto se leerá su identificador y la
        cantidad que se quiere comerciar. Se actualizará el inventario de las dos ciudades y el
        peso y el volumen total de los productos almacenados.
    */
    void comerciar(string id_ciudad1, string id_ciudad2, const CjtProductos& prod);

    /** @brief Redistribuye los productos entre las ciudades del rio
        \pre <em>cierto</em>
        \post La ciudad de la desembocadura comercia con su ciudad río arriba a mano derecha y 
        luego con la ciudad río arriba a mano izquierda, y así sucesivamente.
    */
    void redistribuir(const CjtProductos& prod);

    /** @brief Hace un viaje con el barco
        \pre <em>cierto</em>
        \post El barco busca la ruta a partir de la desembocadura que le permita comprar y 
        vender el mayor número posible de productos.
        En caso que haya más de una ruta que lo cumpla, se queda con la más corta, y en
        caso de que tengan la misma longitud, se queda con la que viene río arriba a mano
        derecha. Una vez encontrada la ruta, se hace el viaje y se compran y venden los
        productos a lo largo de la ruta, modificándose los inventarios de las ciudades. Se
        escribe el total de unidades de productos compradas y vendidas por el barco.
    */
    void hacer_viaje(Barco& b, const CjtProductos& prod);
};