
#include "BufferPool.h"
#include <iostream>
using namespace std;

BufferPool::BufferPool(int cantidad) {
    if (cantidad < 1) cantidad = 1;

    for (int i = 0; i < cantidad; i++) {
        frames.push_back(Frame(i));
    }
}

int BufferPool::cantidadFrames() const {
    return static_cast<int>(frames.size());
}

int BufferPool::buscarFrameLibre() const {
    for (size_t i = 0; i < frames.size(); i++) {
        if (!frames[i].ocupado)
            return static_cast<int>(i);
    }

    return -1;
}

Frame& BufferPool::obtenerFrame(int frameID) {
    return frames.at(frameID);
}

void BufferPool::cargarPagina(int frameID, Pagina pagina) {
    Frame& f = frames.at(frameID);

    f.pagina = pagina;
    f.ocupado = true;
}

void BufferPool::mostrar() const {
    cout << "\nBUFFER POOL\n";

    for (size_t i = 0; i < frames.size(); i++) {

        cout << "Frame " << i << ": ";

        if (frames[i].ocupado) {

            cout << "Pagina "
                 << frames[i].pagina.pageID
                 << " ("
                 << frames[i].pagina.bytesUsados
                 << "/"
                 << frames[i].pagina.capacidadBytes
                 << " bytes)";

        } else {
            cout << "Vacio";
        }

        cout << "\n";
    }
}
