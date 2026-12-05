#ifndef BUFFERMANAGER_H
#define BUFFERMANAGER_H

#include "Disco.h"
#include "BufferPool.h"
#include "TablaMetadatos.h"
#include "ColaLRU.h"

using namespace std;

const int CANTIDAD_FRAMES = 8;

class BufferManager {
private:
    Disco& disco;
    BufferPool bufferPool;
    TablaMetadatos tabla;
    ColaLRU lru;
    int cantidadFrames;

public:
    BufferManager(Disco& d, int cantidadFrames);

    int solicitarPagina(int pageID);
    void liberarPagina(int frameID);
    void marcarModificada(int frameID);
    int reemplazarPagina();
    void mostrarEstado() const;
    void consultarRegistro(int registroID);
};

#endif