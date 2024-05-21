#include "Ciudad.hh"

typedef map<int, pair<int, int>>::iterator It;
typedef map<int, pair<int, int>>::const_iterator cIt;

Ciudad::Ciudad(){
    peso_total = 0;
    volumen_total = 0;
}

void Ciudad::leer_inventario(const CjtProductos& prod) {
    inventario.clear();
    peso_total = 0;
    volumen_total = 0;
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        int id_prod;
        cin >> id_prod;
        --id_prod;
        int tengo, necesito;
        cin >> tengo >> necesito;

        pair<int, int> tengo_necesito = make_pair(tengo, necesito);
        pair<int, int> peso_volumen = prod.consultar_par(id_prod);
        inventario[id_prod] = tengo_necesito;
        peso_total += tengo_necesito.first*peso_volumen.first;
        volumen_total += tengo_necesito.first*peso_volumen.second;
    }
}

void Ciudad::escribir_ciudad() const{
    for (cIt it = inventario.begin(); it != inventario.end(); ++it) {
        cout << it->first + 1 << ' ' << it->second.first << ' ' << it->second.second << endl;
    }
    escribir_pv_total();
}

void Ciudad::poner_prod(int id_prod, pair<int, int> tengo_necesito, pair<int, int> peso_volumen) {
    It it = inventario.find(id_prod);
    if (it != inventario.end()) {
        cout << "error: la ciudad ya tiene el producto" << endl;
        return;
    }
    inventario[id_prod] = tengo_necesito;
    peso_total += tengo_necesito.first*peso_volumen.first;
    volumen_total += tengo_necesito.first*peso_volumen.second;
    escribir_pv_total();
}

void Ciudad::modificar_prod(int id_prod, pair<int, int> tengo_necesito, pair<int, int> peso_volumen) {
    It it = inventario.find(id_prod);
    if (it == inventario.end()) {
        cout << "error: la ciudad no tiene el producto" << endl;
        return;
    }
    // modifica el peso y el volumen de la cantidad que tiene
    int diferencia = tengo_necesito.first - it->second.first;
    peso_total += diferencia*peso_volumen.first;
    volumen_total += diferencia*peso_volumen.second;
    it->second = tengo_necesito;
    escribir_pv_total();
}

void Ciudad::quitar_prod(int id_prod, pair<int, int> peso_volumen) {
    It it = inventario.find(id_prod);
    if (it == inventario.end()) {
        cout << "error: la ciudad no tiene el producto" << endl;
        return;
    }
    int decremento = it->second.first;
    peso_total -= decremento*peso_volumen.first;
    volumen_total -= decremento*peso_volumen.second;
    inventario.erase(id_prod);
    escribir_pv_total();
}

void Ciudad::consultar_prod(int id_prod) const{
    cIt it = inventario.find(id_prod);
    if (it == inventario.end()) {
        cout << "error: la ciudad no tiene el producto" << endl;
        return;
    }
    cout << it->second.first << ' ' << it->second.second << endl;
}

void Ciudad::escribir_pv_total() const{
    cout << peso_total << ' ' << volumen_total << endl;
}

pair<int, int> Ciudad::tengo_necesito(int id_prod) const{
    cIt it = inventario.find(id_prod);
    if (it == inventario.end()) return {0, 0};
    return it->second;
}

void Ciudad::comprar_vender(int id_prod, int cant, pair<int, int> peso_volumen) {
    It it = inventario.find(id_prod);
    if (it == inventario.end()) return;
    it->second.first += cant;
    peso_total += cant*peso_volumen.first;
    volumen_total += cant*peso_volumen.second;
}

void Ciudad::comerciar(Ciudad& c, const CjtProductos& prod) {
    It it1 = inventario.begin();
    It it2 = c.inventario.begin();
    while (it1 != inventario.end() and it2 != c.inventario.end()) {
        if (it1->first < it2->first) ++it1;
        else if (it1->first > it2->first) ++it2;
        else {
            int id_prod = it1->first;
            int sobra = it1->second.first - it1->second.second;
            int sobra1 = it2->second.first - it2->second.second;
            pair<int, int> peso_volumen = prod.consultar_par(id_prod);

            // Uno tiene el otro necesita
            if (sobra * sobra1 < 0) {
                int cant = min(abs(sobra), abs(sobra1));
                comprar_vender(id_prod, (sobra < 0)? cant : -cant, peso_volumen);
                c.comprar_vender(id_prod, (sobra > 0)? cant: -cant, peso_volumen);
            }
            ++it1;
            ++it2;
        }
    }
}

int Ciudad::consultar_sobra(int id_prod) const{
    cIt it = inventario.find(id_prod);
    if (it == inventario.end()) return 0;
    return it->second.first - it->second.second;
}
