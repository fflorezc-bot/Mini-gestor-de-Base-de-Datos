
#ifndef REGISTRO_H
#define REGISTRO_H

#include <string>
using namespace std;

struct Registro {
    int id = 0;
    int edad = 0;
    string trabajo;
    string estadoCivil;
    string educacion;
    int saldo = 0;
    string vivienda;
    string contacto;

    int calcularBytes() const {
        return to_string(id).size() + to_string(edad).size() + trabajo.size()
             + estadoCivil.size() + educacion.size() + to_string(saldo).size()
             + vivienda.size() + contacto.size() + 7;
    }
};

#endif
