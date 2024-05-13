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


void Cuenca::ciudad_comercia(Ciudad& c, int id, int& cant, const CjtProductos& prod) {
    pair<int, int> tengo_necesito = c.tengo_necesito(id);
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
    // Devuelve la lista de ciudades por las que comercia
    Barco b_aux = b;
    list<string> l = calcular_ruta(b_aux, rio);
    cout << b.c_comprar() + b.c_vender() - (b_aux.c_comprar() + b_aux.c_vender()) << endl;
    // añade la ultima ciudad a la lista de viajes
    if (not l.empty()) b.viajar(l.back());
    // necesario para la funcion ciudad_comerciar ya que incluye c.comprar_vender()
    int c_comprar = -b.c_comprar();
    int c_vender = b.c_vender();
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
}

// comp_vend = true -> compra, comp_vend = false -> vende
void Cuenca::barco_comercia(Barco& b, pair<int, int> tengo_necesito, bool comp_vend) {
    int sobra = tengo_necesito.first - tengo_necesito.second;
    if (sobra < 0 and not comp_vend) {
        int vender = min(b.c_vender(), int(abs(sobra)));
        b.vend(vender);
    }
    else if (sobra > 0 and comp_vend) {
        int comprar = min(b.c_comprar(), int(abs(sobra)));
        b.comp(comprar);
    }
}

// Pre: todas las ciudades del rio tienen que estar en cjtCiudades
// Post: devuelve una lista de todas las ciudades en las que comercia
list<string> Cuenca::calcular_ruta(Barco& b, const BinTree<string>& t) {
    if (b.c_comprar() == 0 and b.c_vender() == 0) return list<string>();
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
    list<string> result;
    if (b.c_comprar() + b.c_vender() < cant_prev) result.push_back(id_ciudad);

    // Viajar a la siguente cuidad
    if (t.left().empty() and t.right().empty()) return result;
    if (t.left().empty()) {
        list<string> l = calcular_ruta(b, t.right());
        result.splice(result.end(), l);
    }
    else if (t.right().empty()) {
        list<string> l = calcular_ruta(b, t.left());
        result.splice(result.end(), l);
    }
    else {
        Barco b1 = b;
        list<string> l1 = calcular_ruta(b, t.right());
        list<string> l2 = calcular_ruta(b1, t.left());
        // Cantidad no comerciada
        int total1 = b.c_comprar() + b.c_vender();
        int total2 = b1.c_comprar() + b1.c_vender();
        
        if (total1 <= total2) result.splice(result.end(), l1);
        else {
            result.splice(result.end(), l2);
            b = b1;
        }

    }
    return result;
}

void Cuenca::escribir_rio() {
    cout << rio << endl;
}