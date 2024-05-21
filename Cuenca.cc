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

// Pre: todas las ciudades del rio deben estar en cjtCiudades
void Cuenca::hacer_viaje(Barco& b, const CjtProductos& prod) {
    // Devuelve la lista de ciudades por las que comercia
    velero v;
    v.comprar = {b.id_comprar(), b.c_comprar()};
    v.vender = {b.id_vender(), b.c_vender()};
    list<It> l;
    int p_sold_out = -1;
    int p_nodo = 0;
    bool vende = false;
    rio.setOutputFormat(BinTree<string>::VISUALFORMAT);
    cout << rio << endl;
    calcular_ruta(v, rio, l, p_sold_out, p_nodo, vende);
    cout << b.c_comprar() + b.c_vender() - (v.comprar.second + v.vender.second) << endl;
    // añade la ultima ciudad a la lista de viajes
    if (not l.empty()) b.viajar(l.back()->first);

    int id_comprar = b.id_vender();
    int id_vender = b.id_comprar();
    int c_comprar = b.c_vender();
    int c_vender = b.c_comprar();

    for (list<It>::const_iterator it = l.begin(); it != l.end(); ++it) {
        It mit = *it;

        pair<int, int> tengo_necesito_comp = mit->second.tengo_necesito(id_comprar);
        pair<int, int> tengo_necesito_vend = mit->second.tengo_necesito(id_vender);

        int sobra_comp = tengo_necesito_comp.first - tengo_necesito_comp.second;
        int sobra_vend = tengo_necesito_vend.first - tengo_necesito_vend.second;

        if (sobra_comp < 0) mit->second.Ciudad::comprar_vender(id_comprar, min(c_comprar, abs(sobra_comp)), prod.consultar_par(id_comprar));
        if (sobra_vend > 0) mit->second.Ciudad::comprar_vender(id_vender, -min(c_vender, abs(sobra_vend)), prod.consultar_par(id_vender));
    }
}

// Pre: todas las ciudades del rio tienen que estar en cjtCiudades
// Post: devuelve una lista de todas las ciudades en las que comercia
void Cuenca::calcular_ruta(velero& v, const BinTree<string>& t, list<It>& l, int& p_sold_out, int& p_nodo, bool& comercia) {
    if (t.empty()) return;
    if (p_sold_out != -1 and p_sold_out <= p_nodo) return;
    if (v.comprar.second == 0 and v.vender.second == 0) {
        p_sold_out = p_nodo;
        return;
    }

    // Comercia con el nodo actual
    It it = cjtCiudades.find(t.value());

    pair<int, int> tengo_necesito_comp = it->second.tengo_necesito(v.comprar.first);
    pair<int, int> tengo_necesito_vend = it->second.tengo_necesito(v.vender.first);

    int cant_prev = v.comprar.second + v.vender.second;

    int sobra_comp = tengo_necesito_comp.first - tengo_necesito_comp.second;
    int sobra_vend = tengo_necesito_vend.first - tengo_necesito_vend.second;

    if (sobra_comp > 0) v.comprar.second -= min(v.comprar.second, abs(sobra_comp));
    if (sobra_vend < 0) v.vender.second -= min(v.vender.second, abs(sobra_vend));
    
    int cant = v.comprar.second + v.vender.second;
    if (cant < cant_prev) {
        l.push_back(it);
        comercia = true;
        cout << t.value() << " comerciado: " << cant_prev - cant << endl;
    }

    // Viajar a la siguente cuidad
    velero v1 = v;
    list<It> l1 = l;
    int p_prev = p_nodo;
    ++p_nodo;
    int p_nodo1 = p_nodo;
    bool com = false;
    bool com1 = false;
    calcular_ruta(v, t.left(), l, p_sold_out, p_nodo, com);
    calcular_ruta(v1, t.right(), l1, p_sold_out, p_nodo1, com1);
    if (com or com1) comercia = true;
    if (not com) p_nodo = p_prev;
    if (not com1) p_nodo1 = p_prev;

    // Cantidad comerciada
    int comerciado = cant - (v.comprar.second + v.vender.second);
    int comerciado1 = cant - (v1.comprar.second + v1.vender.second);

    if (comerciado < comerciado1 or (comerciado == comerciado1 and p_nodo > p_nodo1)) {
        l = l1;
        v = v1;
        p_nodo = p_nodo1;
    }
}