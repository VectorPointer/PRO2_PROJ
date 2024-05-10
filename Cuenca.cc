#include "Cuenca.hh"

typedef map<string, Ciudad>::const_iterator cIt;
typedef map<string, Ciudad>::iterator It;

Cuenca::Cuenca() {
    leer_rio();
}

BinTree<string> Cuenca::lr() {
    string s;
    cin >> s;
    if (s == "#") return BinTree<string>();
    cjtCiudades[s];
    BinTree<string> left = lr();
    BinTree<string> right = lr();
    return BinTree<string>(s, left, right);
}

void Cuenca::leer_rio() {
    cjtCiudades.clear();
    rio = lr();
}

void Cuenca::escribir_ciudad(string id_ciudad) const{
    cIt it = cjtCiudades.find(id_ciudad);
    if (it == cjtCiudades.end()) {
        cout << "error: no existe la ciudad" << endl;
        return;
    }
    it->second.Ciudad::escribir_ciudad();
}

void eliminar_basura() {
    int n;
    cin >> n;
    int basura;
    for (int i = 0; i < n*3; ++i) cin >> basura;
}

void Cuenca::leer_inventario(string id_ciudad, const CjtProductos& prod) {
    It it = cjtCiudades.find(id_ciudad);
    if (it == cjtCiudades.end()) {
        cout << "error: no existe la ciudad" << endl;
        eliminar_basura();
        return;
    }
    it->second.Ciudad::leer_inventario(prod);
}

void Cuenca::leer_inventarios(const CjtProductos& prod) {
    string id_ciudad;
    cin >> id_ciudad;
    while (id_ciudad != "#") {
        cjtCiudades[id_ciudad].Ciudad::leer_inventario(prod);
        cin >> id_ciudad;
    }
}

void Cuenca::poner_prod(string id_ciudad, uint id_prod, pair<uint, uint> tengo_necesito, const CjtProductos& prod) {
    if (not prod.existe_producto(id_prod)) {
        cout << "error: no existe el producto" << endl;
        return;
    }
    It it = cjtCiudades.find(id_ciudad);
    if (it == cjtCiudades.end()) {
        cout << "error: no existe la ciudad" << endl;
        return;
    }
    it->second.Ciudad::poner_prod(id_prod, tengo_necesito, prod.consultar_par(id_prod));
}

void Cuenca::modificar_prod(string id_ciudad, uint id_prod, pair<uint, uint> tengo_necesito, const CjtProductos& prod) {
    if (not prod.existe_producto(id_prod)) {
        cout << "error: no existe el producto" << endl;
        return;
    }
    It it = cjtCiudades.find(id_ciudad);
    if (it == cjtCiudades.end()) return;
    it->second.Ciudad::modificar_prod(id_prod, tengo_necesito, prod.consultar_par(id_prod));

}
void Cuenca::quitar_prod(string id_ciudad, uint id_prod, const CjtProductos& prod) {
    if (not prod.existe_producto(id_prod)) {
        cout << "error: no existe el producto" << endl;
        return;
    }
    It it = cjtCiudades.find(id_ciudad);
    if (it == cjtCiudades.end()) {
        cout << "error: no existe la ciudad" << endl;
        return;
    }
    it->second.Ciudad::quitar_prod(id_prod, prod.consultar_par(id_prod));
}

void Cuenca::consultar_prod(string id_ciudad, uint id_prod, const CjtProductos& prod) const{
    if (not prod.existe_producto(id_prod)) {
        cout << "error: no existe el producto" << endl;
        return;
    }
    cIt it = cjtCiudades.find(id_ciudad);
    if (it == cjtCiudades.end()) {
        cout << "error: no existe la ciudad" << endl;
        return;
    }
    it->second.Ciudad::consultar_prod(id_prod);
}

void Cuenca::comerciar(string id_ciudad1, string id_ciudad2, const CjtProductos& prod) {
    It it1 = cjtCiudades.find(id_ciudad1);
    It it2 = cjtCiudades.find(id_ciudad2);
    if (it1 == cjtCiudades.end() or it2 == cjtCiudades.end()) {
        cout << "error: no existe la ciudad" << endl;
        return;
    }
    if (it1->first == it2->first) {
        cout << "error: ciudad repetida" << endl;
        return;
    }
    it1->second.comerciar(it2->second, prod);
}

void Cuenca::redistribuir(const CjtProductos& prod) {
    red(rio, prod);
}

void Cuenca::red(const BinTree<string>& t, const CjtProductos& prod) {
    if (t.left().empty() and t.right().empty()) return;
    if (t.left().empty()) {
        comerciar(t.value(), t.right().value(), prod);
        red(t.right(), prod);
    }
    if (t.right().empty()) {
        comerciar(t.value(), t.left().value(), prod);
        red(t.left(), prod);
    }
    else {
        comerciar(t.value(), t.left().value(), prod);
        comerciar(t.value(), t.right().value(), prod);
        red(t.left(), prod);
        red(t.right(), prod);
    }
}


void Cuenca::ciudad_comercia(Ciudad& c, uint id, int& cant, const CjtProductos& prod) {
    pair<uint, uint> tengo_necesito = c.tengo_necesito(id);
    int sobra = tengo_necesito.first - tengo_necesito.second;
    if (sobra * cant < 0) {
        int comerciar = min(abs(cant), abs(sobra));
        if (cant < 0) comerciar = -comerciar;
        cant -= comerciar;
        c.Ciudad::comprar_vender(id, comerciar, prod.consultar_par(id));
    }
}

// Pre: todas las ciudades del rio deben estar en cjtCiudades
void Cuenca::hacer_viaje(Barco& b, const CjtProductos& prod) {
    int c_comprar = b.c_comprar();
    int c_vender = b.c_vender();
    Barco b_prev = b;
    calcular_ruta(b, rio);
    // Devuelve la cantidad para comerciar inicial
    b.modificar_barco(make_pair(b.id_comprar(), c_comprar), make_pair(b.id_vender(), c_vender), prod);
    list<string> l = b.consultar_viajes();

    // necesario para la funcion ciudad_comerciar ya que incluye c.comprar_vender()
    c_comprar = -c_comprar;
    for (list<string>::iterator it = l.begin(); it != l.end(); ++it) {
        string id_ciudad = *it;
        It mit = cjtCiudades.find(id_ciudad);
        if (mit->second.esta_prod(b.id_comprar())) {
            ciudad_comercia(mit->second, b.id_comprar(), c_comprar, prod);
        }
        if (mit->second.esta_prod(b.id_vender())) {
            ciudad_comercia(mit->second, b.id_vender(), c_vender, prod);
        }
    }
    int comercio = int (b.c_comprar() + b.c_vender() - (-c_comprar + c_vender));
    if (comercio > 0) b_prev.viajar(l.back());
    b = b_prev;
    cout << comercio << endl;
}

// comp_vend = true -> compra, comp_vend = false -> vende
void Cuenca::barco_comercia(Barco& b, pair<uint, uint> tengo_necesito, bool comp_vend) {
    int sobra = tengo_necesito.first - tengo_necesito.second;
    if (sobra < 0 and not comp_vend) {
        uint vender = min(b.c_vender(), uint(abs(sobra)));
        b.vend(vender);
    }
    else if (sobra > 0 and comp_vend) {
        uint comprar = min(b.c_comprar(), uint(abs(sobra)));
        b.comp(comprar);
    }
}

// Pre: todas las ciudades del rio tienen que estar en cjtCiudades
void Cuenca::calcular_ruta(Barco& b, const BinTree<string>& t) {
    if (b.c_comprar() == 0 and b.c_vender() == 0) return;
    //int cant_prev = b.c_comprar() + b.c_vender();
    // Comercia con el nodo actual
    string id_ciudad = t.value();
    It it = cjtCiudades.find(id_ciudad);
    Ciudad c = it->second;
    if (c.esta_prod(b.id_comprar())) {
        pair<uint, uint> tengo_necesito = c.tengo_necesito(b.id_comprar());
        barco_comercia(b, tengo_necesito, true);
    }
    if (c.esta_prod(b.id_vender())) {
        pair<uint, uint> tengo_necesito = c.tengo_necesito(b.id_vender());
        barco_comercia(b, tengo_necesito, false);
    }
    
    //if (b.c_comprar() + b.c_vender() < cant_prev) b.viajar(id_ciudad);
    b.viajar(id_ciudad);

    // Viajar a la siguente cuidad
    if (t.left().empty() and t.right().empty()) return;
    if (t.left().empty()) {
        Barco b1 = b;
        calcular_ruta(b1, t.right());
        int total0 = b.c_comprar() + b.c_vender();
        int total1 = b1.c_comprar() + b1.c_vender();
        if (total0 > total1) b = b1;
    }
    else if (t.right().empty()) {
        Barco b1 = b;
        calcular_ruta(b1, t.left());
        int total0 = b.c_comprar() + b.c_vender();
        int total1 = b1.c_comprar() + b1.c_vender();
        if (total0 > total1) b = b1;
    }
    else {
        Barco b1 = b;
        Barco b2 = b;
        calcular_ruta(b1, t.right());
        calcular_ruta(b2, t.left());
        // Cantidad no comerciada
        int total0 = b.c_comprar() + b.c_vender();
        int total1 = b1.c_comprar() + b1.c_vender();
        int total2 = b2.c_comprar() + b2.c_vender();
        // Se selecciona la ruta donde se comercia mas, 
        // si hay varias iguales se selecciona la mas corta, 
        // si hay varias iguales se selecciona la de la derecha
        if (total0 > total1 or total0 > total2) {
            if (total2 < total1) b = b2;
            else if (total2 > total1) b = b1;
            else {
                if (b2.v_size() < b1.v_size()) b = b2;
                else b = b1;
            }
        }
    }
}

void Cuenca::escribir_rio() {
    cout << rio << endl;
}