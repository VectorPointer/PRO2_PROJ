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
    if (not t.left().empty()) {
        It it = cjtCiudades.find(t.left().value());
        c.Ciudad::comerciar(it->second, prod);
        red(t.left(), prod, it->second);
    }
    if (not t.right().empty()) {
        It it = cjtCiudades.find(t.right().value());
        c.Ciudad::comerciar(it->second, prod);
        red(t.right(), prod, it->second);
    }
}

struct viaje {
    It it;
    int b_compra;
    int b_vende;
};

// Pre: todas las ciudades del rio deben estar en cjtCiudades
void Cuenca::hacer_viaje(Barco& b, const CjtProductos& prod) {
    // Devuelve la lista de ciudades por las que comercia
    Barco b_aux = b;
    list<viaje> l;
    int p_sold_out = -1;
    int p_nodo = 0;
    bool vende = false;
    calcular_ruta(b_aux, rio, l, p_sold_out, p_nodo, vende);
    cout << b.c_comprar() + b.c_vender() - (b_aux.c_comprar() + b_aux.c_vender()) << endl;
    // añade la ultima ciudad a la lista de viajes
    if (not l.empty()) b.viajar(l.back().it->first);

    for (list<viaje>::iterator i = l.begin(); i != l.end(); ++i) {
        It mit = i->it;
        mit->second.Ciudad::comprar_vender(b.id_comprar(), -i->b_compra, prod.consultar_par(b.id_comprar()));
        mit->second.Ciudad::comprar_vender(b.id_vender(), i->b_vende, prod.consultar_par(b.id_vender()));
    }
}

// Pre: todas las ciudades del rio tienen que estar en cjtCiudades
// Post: devuelve una lista de todas las ciudades en las que comercia
void Cuenca::calcular_ruta(Barco& b, const BinTree<string>& t, list<viaje>& l, int& p_sold_out, int& p_nodo, bool& vende) {
    if (t.empty()) return;
    if (p_sold_out != -1 and p_sold_out <= p_nodo) return;
    if (b.c_comprar() == 0 and b.c_vender() == 0) {
        p_sold_out = p_nodo;
        return;
    }
    int c_comprar = b.c_comprar();
    int c_vender = b.c_vender();
    int cant_prev = c_comprar + c_vender;
    // Comercia con el nodo actual
    It it = cjtCiudades.find(t.value());

    pair<int, int> tengo_necesito_comp = it->second.tengo_necesito(b.id_comprar());
    pair<int, int> tengo_necesito_vend = it->second.tengo_necesito(b.id_vender());

    int sobra_comp = tengo_necesito_comp.first - tengo_necesito_comp.second;
    int sobra_vend = tengo_necesito_vend.first - tengo_necesito_vend.second;

    if (sobra_comp > 0) b.comp(min(b.c_comprar(), abs(sobra_comp)));
    if (sobra_vend < 0) b.vend(min(b.c_vender(), abs(sobra_vend)));
    
    int cant = b.c_comprar() + b.c_vender();
    if (cant < cant_prev) {
        viaje v;
        v.it = it;
        v.b_compra = c_comprar - b.c_comprar();
        v.b_vende = c_vender - b.c_vender();
        l.push_back(v);
        vende = true;
    }

    // Viajar a la siguente cuidad
    Barco b1 = b;
    list<viaje> l1 = l;
    int p_prev = p_nodo;
    ++p_nodo;
    int p_nodo1 = p_nodo;
    bool v = false;
    bool v1 = false;
    calcular_ruta(b, t.left(), l, p_sold_out, p_nodo, v);
    calcular_ruta(b1, t.right(), l1, p_sold_out, p_nodo1, v1);
    if (v or v1) vende = true;
    if (not v) p_nodo = p_prev;
    if (not v1) p_nodo1 = p_prev;

    // Cantidad comerciada
    int comerciado = cant - (b.c_comprar() + b.c_vender());
    int comerciado1 = cant - (b1.c_comprar() + b1.c_vender());

    if (comerciado < comerciado1 or (comerciado == comerciado1 and p_nodo > p_nodo1)) {
        l = l1;
        b = b1;
        p_nodo = p_nodo1;
    }
}