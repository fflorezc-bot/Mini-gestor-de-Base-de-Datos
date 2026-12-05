#ifndef DISCO_H
#define DISCO_H

#include <vector>
#include "Pagina.h"
using namespace std;

class Disco {
private:
    vector<Pagina> paginas;

public:
    void guardarPaginas(vector<Pagina> lista);
    Pagina obtenerPagina(int pageID) const;
    void guardarPagina(Pagina pagina);
    int cantidadPaginas() const;
    int buscarPaginaPorRegistroID(int registroID) const;
};

#endif