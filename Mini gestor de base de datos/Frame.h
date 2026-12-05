#ifndef FRAME_H
#define FRAME_H

#include "Pagina.h"
using namespace std;

struct Frame {
    int frameID;
    bool ocupado;
    Pagina pagina;

    Frame(int id = 0) {
        frameID = id;
        ocupado = false;
    }
};

#endif
