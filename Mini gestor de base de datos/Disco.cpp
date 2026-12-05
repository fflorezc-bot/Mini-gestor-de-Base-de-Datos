#include "Disco.h"
#include <stdexcept>
using namespace std;

void Disco::guardarPaginas(vector<Pagina> lista) {
    paginas = lista;
}

Pagina Disco::obtenerPagina(int pageID) const {
    return paginas.at(pageID);
}

void Disco::guardarPagina(Pagina pagina) {

    if (pagina.pageID < 0 ||
        pagina.pageID >= static_cast<int>(paginas.size())) {

        throw out_of_range("ID de pagina fuera del disco");
    }

    paginas[pagina.pageID] = pagina;
}

int Disco::cantidadPaginas() const {
    return static_cast<int>(paginas.size());
}

int Disco::buscarPaginaPorRegistroID(int registroID) const {

    for (size_t i = 0; i < paginas.size(); i++) {

        for (size_t j = 0; j < paginas[i].registros.size(); j++) {

            if (paginas[i].registros[j].id == registroID) {
                return paginas[i].pageID;
            }
        }
    }

    return -1;
}