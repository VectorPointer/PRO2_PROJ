#include "Barco.hh"

Barco::Barco() {
    pair<uint, uint> comprar;
    pair<uint, uint> vender;
    cin >> comprar.first >> comprar.second >> vender.first >> vender.second;
    --comprar.first;
    --vender.first;
    this->comprar = comprar;
    this->vender = vender;
}

void Barco::escribir_barco() const{
    cout << comprar.first + 1 << ' ' << comprar.second << ' ' << vender.first + 1 << ' ' << vender.second << endl;
    for (list<string>::const_iterator it = viajes.begin(); it != viajes.end(); ++it) {
        cout << *it << endl;   
    }
}

void Barco::modificar_barco(pair<uint, uint> comprar, pair<uint, uint> vender, const CjtProductos& prod) {
    if (not prod.existe_producto(comprar.first) or not prod.existe_producto(vender.first)) {
        cout << "error: no existe el producto" << endl;
        return;
    }
    if (comprar.first == vender.first) {
        cout << "error: no se puede comprar y vender el mismo producto" << endl;
        return;
    }
    this->comprar = comprar;
    this->vender = vender;
}

uint Barco::id_comprar() const{
    return comprar.first;
}

uint Barco::c_comprar() const{
    return comprar.second;
}

uint Barco::id_vender() const{
    return vender.first;
}

uint Barco::c_vender() const{
    return vender.second;
}

uint Barco::v_size() const{
    return viajes.size();
}

void Barco::comp(uint cant) {
    comprar.second -= cant;
}

void Barco::vend(uint cant) {
    vender.second -= cant;
}

void Barco::viajar(string id_ciudad) {
    viajes.push_back(id_ciudad);
}

list<string> Barco::consultar_viajes() const{
    return viajes;
}

void Barco::eliminar_viajes() {
    viajes.clear();
}