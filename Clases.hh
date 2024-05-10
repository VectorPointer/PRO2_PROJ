#include <iostream>
#include <utility>
#include <map>
#include <vector>
#include <list>
#include "BinTree.hh"
using namespace std;

class Cuenca
{
private:
    BinTree<string> rio;            // id
    map<string, Ciudad> cjtCiudades;   // id, ciudad

public:
    // Constructor
    Cuenca();

    // Consultor
    void escribir_ciudad(string id_ciudad) const;

    // Modificador
    void leer_rio();
    void redistribuir();
    void leer_inventario(string id_ciudad);
    void leer_inventarios(string id_ciudades);
    void comerciar(string id_ciudad1, string id_ciudad2);

    void poner_prod(string id_ciudad, int id_prod, int tengo, int necesito, const CjtProductos& prod);
    void modificar_prod(string id_ciudad, int id_prod, int tiene, int quiere);
    void quitar_prod(string id_ciudad, int id_prod);
    void consultar_prod(string id_ciudad, int id_prod);
    void hacer_viaje();
};

class Ciudad
{
private:
    struct cant_producto{
        pair<int, int> tengo;       // id, cant
        pair<int, int> necesito;    // id, cant
    };
    map<int, cant_producto> inventario;
public:
    // Constructor
    Ciudad();
};

class CjtProductos
{
private:
    int MAX_SIZE;
    vector<pair<double, double>> productos;   // peso, volumen
    int last;
public:
    // Constructor
    CjtProductos();

    // Consultor
    void consultar_num() const;
    void escribir_producto(int id_prod) const;

    // Modificador
    void agregar_productos(double peso, double volumen);
};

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

    // Modificador
    void modificar_barco(int id_comprar, int cant_comprar, int id_vender, int cant_vender);
    
};
