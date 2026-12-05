#include <iostream>
#include <vector>
#include <limits>

#include "Lector.h"
#include "Disco.h"
#include "BufferManager.h"

using namespace std;

int leerEntero(string mensaje) {

    int numero;

    cout << mensaje;

    while (!(cin >> numero)) {

        if (cin.eof()) return 0;

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        cout << "Ingrese un numero valido: ";
    }

    return numero;
}

int main() {

    Lector lector;

    if (!lector.leerArchivo("registro.txt")) {

        cout << "No se pudo abrir registro.txt. "
             << "Verifique que este en la carpeta del programa.\n";

        return 1;
    }

    lector.crearRegistros();

    vector<Pagina> paginas = lector.crearPaginas();

    Disco disco;

    disco.guardarPaginas(paginas);

    BufferManager manager(disco, CANTIDAD_FRAMES);

    cout << "Registros leidos y cargados en paginas: "
         << paginas.size() << " paginas.\n";

    cout << "Paginas en el disco: "
         << disco.cantidadPaginas() << "\n";

    cout << "Frames en el buffer pool: "
         << CANTIDAD_FRAMES << "\n";

    int opcion = -1;

    while (opcion != 0) {

        cout << "\nMENU\n";

        cout << "1. Solicitar pagina\n";
        cout << "2. Solicitar pagina y dejarla fijada\n";
        cout << "3. Liberar pagina\n";
        cout << "4. Marcar pagina como modificada\n";
        cout << "5. Mostrar estado\n";
        cout << "6. Buscar usuario por ID\n";
        cout << "0. Salir\n";

        opcion = leerEntero("Opcion: ");

        if (opcion == 1) {

            int pageID = leerEntero("ID de la pagina: ");

            int frameID = manager.solicitarPagina(pageID);

            if (frameID != -1) {
                manager.liberarPagina(frameID);
            }

        } else if (opcion == 2) {

            int pageID = leerEntero("ID de la pagina: ");

            int frameID = manager.solicitarPagina(pageID);

            if (frameID != -1) {
                cout << "La pagina queda fijada en el frame "
                     << frameID << ".\n";
            }

        } else if (opcion == 3) {

            int frameID = leerEntero("ID del frame: ");

            manager.liberarPagina(frameID);

        } else if (opcion == 4) {

            int frameID = leerEntero("ID del frame: ");

            manager.marcarModificada(frameID);

        } else if (opcion == 5) {

            manager.mostrarEstado();

        } else if (opcion == 6) {

            int registroID = leerEntero("Ingrese el ID del usuario: ");

            manager.consultarRegistro(registroID);

        } else if (opcion != 0) {

            cout << "Opcion no valida.\n";
        }
    }

    cout << "Hasta luego.\n";

    return 0;
}