#include "CjtProductos.hh"

CjtProductos::CjtProductos(int size) {
    agregar_productos(size);
}

void CjtProductos::consultar_num() const{
    cout << productos.size() << endl;
}

void CjtProductos::agregar_productos(int n) {
    for (int i = 0; i < n; ++i) {
        int peso, volumen;
        cin >> peso >> volumen;
        productos.push_back(make_pair(peso, volumen));
    }
}

void CjtProductos::escribir_producto(int id_prod) const{
    if (not existe_producto(id_prod)) {
        cout << "error: no existe el producto" << endl;
        return;
    }
    cout << id_prod + 1 << ' ' << productos[id_prod].first << ' ' << productos[id_prod].second << endl;
}

bool CjtProductos::existe_producto(int id_prod) const{
    return id_prod < productos.size() and id_prod >= 0;
}

pair<int, int> CjtProductos::consultar_par(int id_prod) const {
    return productos[id_prod];
}