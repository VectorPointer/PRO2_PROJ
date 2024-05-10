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
    vector<pair<uint, uint>> productos;   // peso, volumen

public:
    // Constructor

    /** @brief Creadora por defecto.

        Se ejecuta automáticamente al declarar un producto.
        \pre <em>cierto</em>
        \post El resultado es un producto no inicializado
    */
    CjtProductos(uint size);

    // Consultor
    void consultar_num() const;
    void escribir_producto(uint id_prod) const;
    bool existe_producto(uint id_prod) const;
    pair<uint, uint> consultar_par(uint id_prod) const;

    // Modificador

    // Se agregan n > 0 productos nuevos
    void agregar_productos(uint n);

};
#endif