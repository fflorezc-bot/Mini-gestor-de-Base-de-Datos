#ifndef LECTOR_H
#define LECTOR_H

#include <string>
#include <vector>
#include "Registro.h"
#include "Pagina.h"
using namespace std;

class Lector {
private:
    vector<string> lineas;
    vector<Registro> registros;

public:
    bool leerArchivo(string ruta);
    void crearRegistros();
    vector<Pagina> crearPaginas();
};

#endif
