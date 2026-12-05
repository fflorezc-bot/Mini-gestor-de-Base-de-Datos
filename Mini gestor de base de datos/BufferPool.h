
#ifndef BUFFERPOOL_H
#define BUFFERPOOL_H

#include <vector>
#include "Frame.h"
using namespace std;

class BufferPool {
private:
    vector<Frame> frames;

public:
    BufferPool(int cantidad);

    int cantidadFrames() const;
    int buscarFrameLibre() const;

    Frame& obtenerFrame(int frameID);

    void cargarPagina(int frameID, Pagina pagina);
    void mostrar() const;
};

#endif
