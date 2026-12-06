#include "ColaLRU.h"
#include <iostream>
using namespace std;

ColaLRU::ColaLRU() {
    primero = nullptr;
    ultimo = nullptr;
}

ColaLRU::~ColaLRU() {
    while (primero != nullptr) {
        Nodo* borrar = primero;
        primero = primero->siguiente;
        delete borrar;
    }
}

void ColaLRU::agregarFrame(int frameID) {
    retirarFrame(frameID);

    Nodo* nuevo = new Nodo(frameID);

    if (ultimo == nullptr) {
        primero = nuevo;
        ultimo = nuevo;
    } else {
        nuevo->anterior = ultimo;
        ultimo->siguiente = nuevo;
        ultimo = nuevo;
    }
}

void ColaLRU::retirarFrame(int frameID) {
    Nodo* actual = primero;

    while (actual != nullptr && actual->frameID != frameID)
        actual = actual->siguiente;

    if (actual == nullptr)
        return;

    if (actual->anterior != nullptr)
        actual->anterior->siguiente = actual->siguiente;
    else
        primero = actual->siguiente;

    if (actual->siguiente != nullptr)
        actual->siguiente->anterior = actual->anterior;
    else
        ultimo = actual->anterior;

    delete actual;
}

int ColaLRU::obtenerVictima() const {
    if (primero == nullptr) return -1;
    return primero->frameID;
}

void ColaLRU::mostrar() const {
    cout << "\nCOLA LRU (el primero es la proxima victima): ";
    if (primero == nullptr) cout << "vacia";
    for (Nodo* p = primero; p != nullptr; p = p->siguiente) {
        cout << "Frame " << p->frameID << "  ";
    }
    cout << "\n";
}
