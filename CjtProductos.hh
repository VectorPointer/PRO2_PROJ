/** @file CjtProductos.hh
    @brief Especificación de la clase CjtProductos 
*/

#ifndef _CJTPRODUCTOS_HH_
#define _CJTPRODUCTOS_HH_

using namespace std;
#include <iostream>
#include <vector>

/**
    Los productos tienen un identificador numérico que va desde 1 a un cierto valor máximo. Los
    atributos de un producto son su peso y volumen  
*/

class CjtProductos 
{
private:
    vector<pair<int, int>> productos;   // peso, volumen

public:
    // Constructor

    /** @brief Creadora por defecto.

        Se ejecuta automáticamente al declarar un producto.
        \pre <em>cierto</em>
        \post El resultado es un producto no inicializado
    */
    CjtProductos(int size);

    // Consultor

    /** @brief Escribe el numero de productos que hay

        \pre <em>cierto</em>
        \post Se escribirá el número de productos que hay.
    */
    void consultar_num() const;

    /** @brief Escribe un producto

        \pre <em>cierto</em>
        \post Se leerá el identificador de un producto. Si el producto no existe
        se escribirá un mensaje de error. Si el producto existe, se escribirá su peso y su volumen.
    */
    void escribir_producto(int id_prod) const;

    /** @brief Devuelve si existe un producto

        \pre <em>cierto</em>
        \post Se devolverá si existe un producto.
    */
    bool existe_producto(int id_prod) const;

    /** @brief Devuelve un producto

        \pre <em>cierto</em>
        \post Se devolverá un producto.
    */
    pair<int, int> consultar_par(int id_prod) const;

    // Modificador

    /** @brief Agrega productos

        \pre <em>cierto</em>
        \post Se leerá el peso y el volumen de n productos. Se añadirán los productos al conjunto de productos.
    */
    void agregar_productos(int n);

};
#endif