#include "ColaLRU.h"
#include <iostream>
using namespace std;

void ColaLRU::agregarFrame(int frameID) {
    cola.remove(frameID);
    cola.push_back(frameID);
}

void ColaLRU::retirarFrame(int frameID) {
    cola.remove(frameID);
}

int ColaLRU::obtenerVictima() const {
    if (cola.empty()) return -1;
    return cola.front();
}

void ColaLRU::mostrar() const {
    cout << "\nCOLA LRU (el primero es la proxima victima): ";
    if (cola.empty()) cout << "vacia";
    for (list<int>::const_iterator it = cola.begin(); it != cola.end(); ++it) {
        cout << "Frame " << *it << "  ";
    }
    cout << "\n";
}
