#include "Ciudad.hh"

typedef map<uint, pair<uint, uint>>::iterator It;
typedef map<uint, pair<uint, uint>>::const_iterator cIt;

Ciudad::Ciudad(){
    peso_total = 0;
    volumen_total = 0;
}

void Ciudad::leer_inventario(const CjtProductos& prod) {
    uint n;
    cin >> n;
    for (uint i = 0; i < n; ++i) {
        uint id_prod;
        cin >> id_prod;
        --id_prod;
        uint tengo, necesito;
        cin >> tengo >> necesito;
        pair<uint, uint> tengo_necesito = make_pair(tengo, necesito);
        pair<uint, uint> peso_volumen = prod.consultar_par(id_prod);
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

void Ciudad::poner_prod(uint id_prod, pair<uint, uint> tengo_necesito, pair<uint, uint> peso_volumen) {
    if (esta_prod(id_prod)) {
        cout << "error: la ciudad ya tiene el producto" << endl;
        return;
    }
    inventario[id_prod] = tengo_necesito;
    peso_total += tengo_necesito.first*peso_volumen.first;
    volumen_total += tengo_necesito.first*peso_volumen.second;
    escribir_pv_total();
}

void Ciudad::modificar_prod(uint id_prod, pair<uint, uint> tengo_necesito, pair<uint, uint> peso_volumen) {
    if (not esta_prod(id_prod)) {
        cout << "error: la ciudad no tiene el producto" << endl;
        return;
    }
    uint diferencia = tengo_necesito.first - inventario[id_prod].first;
    peso_total += diferencia*peso_volumen.first;
    volumen_total += diferencia*peso_volumen.second;
    inventario[id_prod] = tengo_necesito;
    escribir_pv_total();
}

void Ciudad::quitar_prod(uint id_prod, pair<uint, uint> peso_volumen) {
    if (not esta_prod(id_prod)) {
        cout << "error: la ciudad no tiene el producto" << endl;
        return;
    }
    uint decremento = inventario[id_prod].first;
    peso_total -= decremento*peso_volumen.first;
    volumen_total -= decremento*peso_volumen.second;
    inventario.erase(id_prod);
    escribir_pv_total();
}

void Ciudad::consultar_prod(uint id_prod) const{
    cIt it = inventario.find(id_prod);
    if (it == inventario.end()) {
        cout << "error: la ciudad no tiene el producto" << endl;
        return;
    }
    cout << it->second.first << ' ' << it->second.second << endl;
}

bool Ciudad::esta_prod(uint id_prod) const{
    cIt it = inventario.find(id_prod);
    return it != inventario.end();
}

void Ciudad::escribir_pv_total() const{
    cout << peso_total << ' ' << volumen_total << endl;
}

// Pre: existe el producto en la ciudad
pair<uint, uint> Ciudad::tengo_necesito(uint id_prod) const{
    cIt it = inventario.find(id_prod);
    return it->second;
}


void Ciudad::comprar_vender(uint id_prod, int cant, pair<uint, uint> peso_volumen) {
    inventario[id_prod].first += cant;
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
            uint id_prod = it1->first;
            pair<uint, uint> peso_volumen = prod.consultar_par(id_prod);
            int sobra1 = it1->second.first - it1->second.second;
            int sobra2 = it2->second.first - it2->second.second;


            // Uno tiene el otro necesita
            if (sobra1 * sobra2 < 0) {
                int cant = min(abs(sobra1), abs(sobra2));
                comprar_vender(id_prod, (sobra1 < 0)? cant : -cant, peso_volumen);
                c.comprar_vender(id_prod, (sobra2 < 0)? cant: -cant, peso_volumen);
            }
            /*
            if (sobra1 < 0 and sobra2 > 0) {
                comprar_vender(id_prod, cant, peso_volumen);
                c.comprar_vender(id_prod, -cant, peso_volumen);
            }
            else if (sobra1 > 0 and sobra2 < 0) {
                comprar_vender(id_prod, -cant, peso_volumen);
                c.comprar_vender(id_prod, cant, peso_volumen);
            }
            */
            ++it1;
            ++it2;
        }
    }
}
