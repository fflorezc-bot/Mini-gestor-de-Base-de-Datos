#include "TablaMetadatos.h"
#include <iostream>
using namespace std;

TablaMetadatos::TablaMetadatos(int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        entradas.push_back(Metadata(i));
    }
}

Metadata& TablaMetadatos::buscarPorFrame(int frameID) {
    return entradas[frameID];
}

int TablaMetadatos::buscarPorPagina(int pageID) const {
    if (pageID < 0) return -1;
    for (size_t i = 0; i < entradas.size(); i++) {
        if (entradas[i].pageID == pageID) return i;
    }
    return -1;
}

void TablaMetadatos::actualizarMetadata(int frameID, int pageID, bool dirtyBit, int pinCount) {
    entradas[frameID].pageID = pageID;
    entradas[frameID].dirtyBit = dirtyBit;
    entradas[frameID].pinCount = pinCount;
}

void TablaMetadatos::mostrar() const {
    cout << "\nTABLA DE METADATOS\n";
    cout << "Frame\tPagina\tDirty\tPin\n";
    for (size_t i = 0; i < entradas.size(); i++) {
        cout << entradas[i].frameID << "\t";
        if (entradas[i].pageID == -1) cout << "-";
        else cout << entradas[i].pageID;
        cout << "\t" << entradas[i].dirtyBit
             << "\t" << entradas[i].pinCount << "\n";
    }
}
