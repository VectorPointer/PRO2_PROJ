#include "Cuenca.hh"

int main() {
    uint n;
    cin >> n;
    CjtProductos productos(n);
    Cuenca cuenca;
    Barco barco;

    string instr;
    cin >> instr;
    while (instr != "fin") {
        if (instr == "leer_rio" or instr == "lr") {
            cuenca.leer_rio();
            barco.eliminar_viajes();
            cout << '#' << instr << endl;
        }
        else if (instr == "leer_inventario" or instr == "li") {
            string id_ciudad;
            cin >> id_ciudad;
            cout << '#' << instr << ' ' << id_ciudad << endl;
            cuenca.leer_inventario(id_ciudad, productos);
        }
        else if (instr == "leer_inventarios" or instr == "ls") {
            cout << '#' << instr << endl;
            cuenca.leer_inventarios(productos);
        }
        else if (instr == "modificar_barco" or instr == "mb") {
            pair<uint, uint> comprar, vender;
            cin >> comprar.first >> comprar.second >> vender.first >> vender.second;
            --comprar.first;
            --vender.first;
            cout << '#' << instr << endl;
            barco.modificar_barco(comprar, vender, productos);
        }
        else if (instr == "escribir_barco" or instr == "eb") {
            cout << '#' << instr << endl;
            barco.escribir_barco();
        }
        else if (instr == "consultar_num" or instr == "cn") {
            cout << '#' << instr << endl;
            productos.consultar_num();
        }
        else if (instr == "agregar_productos" or instr == "ap") {
            int n;
            cin >> n;
            cout << '#' << instr << ' ' << n << endl;
            productos.agregar_productos(n);
        }
        else if (instr == "escribir_producto" or instr == "ep") {
            uint id_prod;
            cin >> id_prod;
            cout << '#' << instr << ' ' << id_prod << endl;
            productos.escribir_producto(--id_prod);
        }
        else if (instr == "escribir_ciudad" or instr == "ec") {
            string id_ciudad;
            cin >> id_ciudad;
            cout << '#' << instr << ' ' << id_ciudad <<endl;
            cuenca.escribir_ciudad(id_ciudad);
        }
        else if (instr == "poner_prod" or instr == "pp") {
            string id_ciudad;
            uint id_prod;
            pair<uint, uint> tengo_necesito;
            cin >> id_ciudad >> id_prod >> tengo_necesito.first >> tengo_necesito.second;
            cout << '#' << instr << ' ' << id_ciudad << ' ' << id_prod << endl;
            cuenca.poner_prod(id_ciudad, --id_prod, tengo_necesito, productos);
        }
        else if (instr == "modificar_prod" or instr == "mp") {
            string id_ciudad;
            uint id_prod;
            pair<uint, uint> tengo_necesito;
            cin >> id_ciudad >> id_prod >> tengo_necesito.first >> tengo_necesito.second;
            cout << '#' << instr << ' ' << id_ciudad << ' ' << id_prod << endl;
            cuenca.modificar_prod(id_ciudad, --id_prod, tengo_necesito, productos);
        }
        else if (instr == "quitar_prod" or instr == "qp") {
            string id_ciudad;
            uint id_prod;
            cin >> id_ciudad >> id_prod;
            cout << '#' << instr << ' ' << id_ciudad << ' ' << id_prod << endl;
            cuenca.quitar_prod(id_ciudad, --id_prod, productos);
        }
        else if (instr == "consultar_prod" or instr == "cp") {
            string id_ciudad;
            uint id_prod;
            cin >> id_ciudad >> id_prod;
            cout << '#' << instr << ' ' << id_ciudad << ' ' << id_prod << endl;
            cuenca.consultar_prod(id_ciudad, --id_prod, productos);
        }
        else if (instr == "comerciar" or instr == "co") {
            string ciudad1, ciudad2;
            cin >> ciudad1 >> ciudad2;
            cout << '#' << instr << ' ' << ciudad1 << ' ' << ciudad2 << endl;
            cuenca.comerciar(ciudad1, ciudad2, productos);
        }
        else if (instr == "redistribuir" or instr == "re") {
            cout << '#' << instr << endl;
            cuenca.redistribuir(productos);
        }
        else if (instr == "hacer_viaje" or instr == "hv") {
            cout << '#' << instr << endl;
            cuenca.hacer_viaje(barco, productos);
        }
        else if (instr == "//") {
            string s;
            getline(cin, s);
        }
        else if (instr == "escribir_rio") cuenca.escribir_rio();
        else {
            cout << "error: instruccion incorrecta" << endl;
        }
        cin >> instr;
    }
}
