#include "Pagina.h"
using namespace std;

Pagina::Pagina(int id) {
    pageID = id;
    capacidadBytes = 600;
    bytesUsados = 0;
}

bool Pagina::agregarRegistro(Registro r) {
    int bytes = r.calcularBytes();
    if (bytesUsados + bytes > capacidadBytes) return false;
    registros.push_back(r);
    bytesUsados += bytes;
    return true;
}

bool Pagina::estaLlena() const {
    return bytesUsados >= capacidadBytes;
}
