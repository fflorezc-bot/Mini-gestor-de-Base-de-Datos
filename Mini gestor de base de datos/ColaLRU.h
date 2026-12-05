#ifndef COLALRU_H
#define COLALRU_H

#include <list>
using namespace std;

class ColaLRU {
private:
    list<int> cola;

public:
    void agregarFrame(int frameID);
    void retirarFrame(int frameID);
    int obtenerVictima() const;
    void mostrar() const;
};

#endif
