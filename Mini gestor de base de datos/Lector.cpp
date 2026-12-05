
#include "Lector.h"
#include <fstream>
#include <sstream>
using namespace std;

bool Lector::leerArchivo(string ruta) {
    ifstream archivo(ruta.c_str());

    if (!archivo.is_open())
        return false;

    lineas.clear();
    registros.clear();

    string linea;

    // Saltar encabezado
    getline(archivo, linea);

    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r')
            linea.pop_back();

        if (!linea.empty())
            lineas.push_back(linea);
    }

    return true;
}

void Lector::crearRegistros() {
    registros.clear();

    for (size_t i = 0; i < lineas.size(); i++) {
        string campos[8];
        stringstream separador(lineas[i]);
        bool correcta = true;

        // Leer las 8 columnas
        for (int j = 0; j < 8; j++) {
            if (!getline(separador, campos[j], '\t')) {
                correcta = false;
                break;
            }
        }

        if (!correcta)
            continue;

        try {
            Registro r;

            r.id = stoi(campos[0]);
            r.edad = stoi(campos[1]);
            r.trabajo = campos[2];
            r.estadoCivil = campos[3];
            r.educacion = campos[4];
            r.saldo = stoi(campos[5]);
            r.vivienda = campos[6];
            r.contacto = campos[7];

            registros.push_back(r);

        } catch (...) {
            continue;
        }
    }
}

vector<Pagina> Lector::crearPaginas() {
    vector<Pagina> paginas;
    Pagina actual(0);

    for (size_t i = 0; i < registros.size(); i++) {
        if (!actual.agregarRegistro(registros[i])) {
            paginas.push_back(actual);

            actual = Pagina(static_cast<int>(paginas.size()));

            actual.agregarRegistro(registros[i]);
        }
    }

    if (actual.bytesUsados > 0)
        paginas.push_back(actual);

    return paginas;
}
