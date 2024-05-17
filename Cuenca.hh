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

    void escribir_rio();
    void barco_comercia(Barco& b, pair<int, int> tengo_necesito, bool comp_vend);
    void ciudad_comercia(Ciudad& c, int id, int& cant, const CjtProductos& prod, bool comprar_vender);
    void lr(BinTree<string>& t);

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
    void consultar_prod(string id_ciudad, int id_prod, const CjtProductos& prod) const;

    // Modificador
    void leer_rio();
    void leer_inventario(string id_ciudad, const CjtProductos& prod);
    void leer_inventarios(const CjtProductos& prod);

    void poner_prod(string id_ciudad, int id_prod, pair<int, int> tengo_necesito, const CjtProductos& prod);
    void modificar_prod(string id_ciudad, int id_prod, pair<int, int> tengo_necesito, const CjtProductos& prod);
    void quitar_prod(string id_ciudad, int id_prod, const CjtProductos& prod);
    void comerciar(string id_ciudad1, string id_ciudad2, const CjtProductos& prod);
    void redistribuir(const CjtProductos& prod);
    void red(const BinTree<string>& t, const CjtProductos& prod, Ciudad& c);
    void hacer_viaje(Barco& b, const CjtProductos& prod);
    void calcular_ruta(Barco& b, const BinTree<string>& t, list<string>& l, int& p_sold_out, int& p_nodo, bool& vende);

};