#ifndef COLALRU_H
#define COLALRU_H

struct Nodo {
    int frameID;
    Nodo* anterior;
    Nodo* siguiente;

    Nodo(int id) {
        frameID = id;
        anterior = nullptr;
        siguiente = nullptr;
    }
};

class ColaLRU {
private:
    Nodo* primero;
    Nodo* ultimo;

public:
    ColaLRU();
    ~ColaLRU();
    ColaLRU(const ColaLRU&) = delete;
    ColaLRU& operator=(const ColaLRU&) = delete;

    void agregarFrame(int frameID);
    void retirarFrame(int frameID);
    int obtenerVictima() const;
    void mostrar() const;
};

#endif
