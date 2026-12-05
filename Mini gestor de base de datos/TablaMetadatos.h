#ifndef TABLAMETADATOS_H
#define TABLAMETADATOS_H

#include <vector>
#include "Metadata.h"
using namespace std;

class TablaMetadatos {
private:
    vector<Metadata> entradas;

public:
    TablaMetadatos(int cantidad);
    Metadata& buscarPorFrame(int frameID);
    int buscarPorPagina(int pageID) const;
    void actualizarMetadata(int frameID, int pageID, bool dirtyBit, int pinCount);
    void mostrar() const;
};

#endif
