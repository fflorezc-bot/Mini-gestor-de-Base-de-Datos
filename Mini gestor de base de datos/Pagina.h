#ifndef PAGINA_H
#define PAGINA_H

#include <vector>
#include "Registro.h"
using namespace std;

struct Pagina {
    int pageID;
    vector<Registro> registros;
    int capacidadBytes;
    int bytesUsados;

    Pagina(int id = -1);
    bool agregarRegistro(Registro r);
    bool estaLlena() const;
};

#endif
