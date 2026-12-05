#include "BufferManager.h"
#include <iostream>
using namespace std;

BufferManager::BufferManager(Disco& d, int cantidadFrames)
    : disco(d),
      bufferPool(cantidadFrames),
      tabla(cantidadFrames),
      cantidadFrames(cantidadFrames) {
}

int BufferManager::solicitarPagina(int pageID) {

    if (pageID < 0 || pageID >= disco.cantidadPaginas()) {
        cout << "La pagina " << pageID << " no existe en el disco.\n";
        return -1;
    }

    int frameID = tabla.buscarPorPagina(pageID);

    if (frameID != -1) {
        Metadata& m = tabla.buscarPorFrame(frameID);

        if (m.pinCount == 0)
            lru.retirarFrame(frameID);

        m.pinCount++;

        cout << "PAGE HIT: la pagina ya estaba en el frame "
             << frameID << ".\n";

        return frameID;
    }

    cout << "PAGE MISS: la pagina se trae desde el disco.\n";

    frameID = bufferPool.buscarFrameLibre();

    if (frameID == -1)
        frameID = reemplazarPagina();

    if (frameID == -1) {
        cout << "Todos los frames estan en uso, no se puede cargar la pagina.\n";
        return -1;
    }

    bufferPool.cargarPagina(frameID, disco.obtenerPagina(pageID));

    tabla.actualizarMetadata(frameID, pageID, false, 1);

    cout << "Pagina " << pageID << " cargada en el frame "
         << frameID << ".\n";

    return frameID;
}

void BufferManager::liberarPagina(int frameID) {

    if (frameID < 0 || frameID >= cantidadFrames) {
        cout << "Ese frame no existe.\n";
        return;
    }

    Metadata& m = tabla.buscarPorFrame(frameID);

    if (m.pageID == -1) {
        cout << "Ese frame esta vacio.\n";
        return;
    }

    if (m.pinCount == 0) {
        cout << "Esa pagina ya estaba liberada.\n";
        return;
    }

    m.pinCount--;

    cout << "Pagina liberada. Pin Count = "
         << m.pinCount << ".\n";

    if (m.pinCount == 0)
        lru.agregarFrame(frameID);
}

void BufferManager::marcarModificada(int frameID) {

    if (frameID < 0 || frameID >= cantidadFrames) {
        cout << "Ese frame no existe.\n";
        return;
    }

    Metadata& m = tabla.buscarPorFrame(frameID);

    if (m.pageID == -1) {
        cout << "Ese frame esta vacio.\n";
        return;
    }

    m.dirtyBit = true;

    cout << "Dirty Bit del frame " << frameID
         << " ahora vale 1.\n";
}

int BufferManager::reemplazarPagina() {

    int victima = lru.obtenerVictima();

    if (victima == -1)
        return -1;

    Metadata& m = tabla.buscarPorFrame(victima);

    if (m.dirtyBit) {
        disco.guardarPagina(bufferPool.obtenerFrame(victima).pagina);

        cout << "La pagina " << m.pageID
             << " estaba modificada y se guardo en el disco.\n";
    }

    cout << "LRU reemplaza la pagina " << m.pageID
         << " del frame " << victima << ".\n";

    lru.retirarFrame(victima);

    bufferPool.obtenerFrame(victima).ocupado = false;

    tabla.actualizarMetadata(victima, -1, false, 0);

    return victima;
}

void BufferManager::mostrarEstado() const {

    bufferPool.mostrar();
    tabla.mostrar();
    lru.mostrar();
}

void BufferManager::consultarRegistro(int registroID) {

    int pageID = disco.buscarPaginaPorRegistroID(registroID);

    if (pageID == -1) {
        cout << "Usuario no encontrado.\n";
        return;
    }

    cout << "\nUsuario encontrado en la pagina "
         << pageID << ".\n";

    int frameID = solicitarPagina(pageID);

    if (frameID == -1) {
        cout << "No se pudo cargar la pagina.\n";
        return;
    }

    Pagina& pagina = bufferPool.obtenerFrame(frameID).pagina;

    for (size_t i = 0; i < pagina.registros.size(); i++) {

        Registro& r = pagina.registros[i];

        if (r.id == registroID) {

            cout << "\n===== DATOS DEL USUARIO =====\n";
            cout << "ID: " << r.id << "\n";
            cout << "Edad: " << r.edad << "\n";
            cout << "Trabajo: " << r.trabajo << "\n";
            cout << "Estado civil: " << r.estadoCivil << "\n";
            cout << "Educacion: " << r.educacion << "\n";
            cout << "Saldo: " << r.saldo << "\n";
            cout << "Vivienda: " << r.vivienda << "\n";
            cout << "Contacto: " << r.contacto << "\n";
            cout << "=============================\n";

            liberarPagina(frameID);
            return;
        }
    }

    liberarPagina(frameID);

    cout << "No se encontro el registro.\n";
}