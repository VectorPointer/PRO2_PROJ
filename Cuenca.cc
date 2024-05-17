#include "Cuenca.hh"

typedef map<string, Ciudad>::const_iterator cIt;
typedef map<string, Ciudad>::iterator It;

Cuenca::Cuenca() {
    leer_rio();
}

void Cuenca::lr(BinTree<string>& t) {
    string s;
    cin >> s;
    if (s == "#") return;
    cjtCiudades[s];
    BinTree<string> left;
    lr(left);
    BinTree<string> right;
    lr(right);
    t = BinTree<string>(s, left, right);
}

void Cuenca::leer_rio() {
    cjtCiudades.clear();
    BinTree<string> t;
    lr(t);
    rio = t;
}

void Cuenca::escribir_ciudad(string id_ciudad) const{
    cIt it = cjtCiudades.find(id_ciudad);
    if (it == cjtCiudades.end()) {
        cout << "error: no existe la ciudad" << endl;
        return;
    }
    it->second.Ciudad::escribir_ciudad();
}

void Cuenca::leer_inventario(string id_ciudad, const CjtProductos& prod) {
    It it = cjtCiudades.find(id_ciudad);
    if (it == cjtCiudades.end()) {
        cout << "error: no existe la ciudad" << endl;
        // elimina basura
        int n;
        cin >> n;
        int basura;
        for (int i = 0; i < n*3; ++i) cin >> basura;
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

void Cuenca::poner_prod(string id_ciudad, int id_prod, pair<int, int> tengo_necesito, const CjtProductos& prod) {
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

void Cuenca::modificar_prod(string id_ciudad, int id_prod, pair<int, int> tengo_necesito, const CjtProductos& prod) {
    if (not prod.existe_producto(id_prod)) {
        cout << "error: no existe el producto" << endl;
        return;
    }
    It it = cjtCiudades.find(id_ciudad);
    if (it == cjtCiudades.end()) return;
    it->second.Ciudad::modificar_prod(id_prod, tengo_necesito, prod.consultar_par(id_prod));

}
void Cuenca::quitar_prod(string id_ciudad, int id_prod, const CjtProductos& prod) {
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

void Cuenca::consultar_prod(string id_ciudad, int id_prod, const CjtProductos& prod) const{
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
    it1->second.Ciudad::comerciar(it2->second, prod);
}

void Cuenca::redistribuir(const CjtProductos& prod) {
    if (rio.empty()) return;
    It it = cjtCiudades.find(rio.value());
    red(rio, prod, it->second);
}

void Cuenca::red(const BinTree<string>& t, const CjtProductos& prod, Ciudad& c) {
    if (t.left().empty() and t.right().empty()) return;
    if (t.right().empty()) {
        It it = cjtCiudades.find(t.left().value());
        c.Ciudad::comerciar(it->second, prod);
        red(t.left(), prod, it->second);
    }
    else if (t.left().empty()) {
        It it = cjtCiudades.find(t.right().value());
        c.Ciudad::comerciar(it->second, prod);
        red(t.right(), prod, it->second);
    }
    else {
        It it1 = cjtCiudades.find(t.left().value());
        It it2 = cjtCiudades.find(t.right().value());
        c.Ciudad::comerciar(it1->second, prod);
        c.Ciudad::comerciar(it2->second, prod);
        red(t.left(), prod, it1->second);
        red(t.right(), prod, it2->second);
    }
}

// comprar_vender == true -> compra, comprar_vender == false -> vende
void Cuenca::ciudad_comercia(Ciudad& c, int id, int& cant, const CjtProductos& prod, bool comprar_vender) {
    pair<int, int> tengo_necesito = c.tengo_necesito(id);
    int sobra = tengo_necesito.first - tengo_necesito.second;
    if ((sobra < 0 and not comprar_vender) or (sobra > 0 and comprar_vender)) {
        int comerciar = min(abs(cant), abs(sobra));
        if (comprar_vender) comerciar = -comerciar;
        cant -= comerciar;
        c.Ciudad::comprar_vender(id, comerciar, prod.consultar_par(id));
    }
}

// Pre: todas las ciudades del rio deben estar en cjtCiudades
void Cuenca::hacer_viaje(Barco& b, const CjtProductos& prod) {
    if (rio.empty()) {
        cout << 0 << endl;
        return;
    }
    // Devuelve la lista de ciudades por las que comercia
    Barco b_aux = b;
    list<string> l;
    int size = -1;
    int p_nodo = 0;
    bool vende = false;
    calcular_ruta(b_aux, rio, l, size, p_nodo, vende);
    cout << b.c_comprar() + b.c_vender() - (b_aux.c_comprar() + b_aux.c_vender()) << endl;
    // añade la ultima ciudad a la lista de viajes
    if (not l.empty()) b.viajar(l.back());
    // necesario para la funcion ciudad_comerciar ya que incluye c.comprar_vender()
    int c_comprar = b.c_comprar();
    int c_vender = b.c_vender();
    for (list<string>::iterator it = l.begin(); it != l.end(); ++it) {
        string id_ciudad = *it;
        It mit = cjtCiudades.find(id_ciudad);
        if (mit->second.esta_prod(b.id_comprar())) {
            ciudad_comercia(mit->second, b.id_comprar(), c_comprar, prod, true);
        }
        if (mit->second.esta_prod(b.id_vender())) {
            ciudad_comercia(mit->second, b.id_vender(), c_vender, prod, false);
        }
    }
}

// comp_vend = true -> compra, comp_vend = false -> vende
void Cuenca::barco_comercia(Barco& b, pair<int, int> tengo_necesito, bool comp_vend) {
    int sobra = tengo_necesito.first - tengo_necesito.second;
    if (sobra < 0 and not comp_vend) {
        int vender = min(b.c_vender(), abs(sobra));
        b.vend(vender);
    }
    else if (sobra > 0 and comp_vend) {
        int comprar = min(b.c_comprar(), abs(sobra));
        b.comp(comprar);
    }
}

// Pre: todas las ciudades del rio tienen que estar en cjtCiudades
// Post: devuelve una lista de todas las ciudades en las que comercia
void Cuenca::calcular_ruta(Barco& b, const BinTree<string>& t, list<string>& l, int& p_sold_out, int& p_nodo, bool& vende) {
    if (b.c_comprar() == 0 and b.c_vender() == 0) {
        p_sold_out = p_nodo;
        return;
    }
    if (p_sold_out != -1 and p_sold_out <= p_nodo) return;
    int cant_prev = b.c_comprar() + b.c_vender();
    // Comercia con el nodo actual
    string id_ciudad = t.value();
    It it = cjtCiudades.find(id_ciudad);
    if (it->second.esta_prod(b.id_comprar())) {
        pair<int, int> tengo_necesito = it->second.tengo_necesito(b.id_comprar());
        barco_comercia(b, tengo_necesito, true);
    }
    if (it->second.esta_prod(b.id_vender())) {
        pair<int, int> tengo_necesito = it->second.tengo_necesito(b.id_vender());
        barco_comercia(b, tengo_necesito, false);
    }

    if (b.c_comprar() + b.c_vender() < cant_prev) {
        l.push_back(id_ciudad);
        vende = true;
    }
    
    ++p_nodo;
    // Viajar a la siguente cuidad
    if (t.left().empty() and t.right().empty()) return;
    if (t.right().empty()) {
        int p_prev = p_nodo;
        bool v = false;
        calcular_ruta(b, t.left(), l, p_sold_out, p_nodo, v);
        if (not v) p_nodo = p_prev;
    }
    else if (t.left().empty()) {
        int p_prev = p_nodo;
        bool v = false;
        calcular_ruta(b, t.right(), l, p_sold_out, p_nodo, v);
        if (not v) p_nodo = p_prev;
    }
    else {
        Barco b1 = b;
        list<string> l1 = l;
        int p_nodo1 = p_nodo;
        int p_prev = p_nodo;
        bool v = false;
        bool v1 = false;
        calcular_ruta(b, t.left(), l, p_sold_out, p_nodo, v);
        calcular_ruta(b1, t.right(), l1, p_sold_out, p_nodo1, v1);
        if (not v) p_nodo = p_prev;
        if (not v1) p_nodo1 = p_prev;

        // Cantidad comerciada
        int vendido1 = cant_prev - (b.c_comprar() + b.c_vender());
        int vendido2 = cant_prev - (b1.c_comprar() + b1.c_vender());
        
        if (vendido1 < vendido2 or (vendido1 == vendido2 and p_nodo > p_nodo1)) {
            l = l1;
            b = b1;
            p_nodo = p_nodo1;
        }
    }
}

void Cuenca::escribir_rio() {
    rio.setOutputFormat(BinTree<string>::VISUALFORMAT);
    cout << rio << endl;
}