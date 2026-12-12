#include <iostream>
#include "interfaz.h"

using namespace std;

int main()
{
    locale::global(locale(""));
    Interfaz app;

    while (app.pantallaInicio()) {
        int op = 0;

        do {
            system("cls");
            app.mostrarMenuPrincipal();
            op = app.leerEnteroValido("Seleccione una opcion: ");
            system("cls");
            switch (op) {
            case 1:
                app.menuCesar();
                break;
            case 2:
                app.menuXor();
                break;
            case 3:
                app.menuVigenere();
                break;
            case 4:
                app.menuHistorial();
                break;
            case 5:
                app.menuAdministracion();
                break;
            case 6:
                app.cerrarSesion();
                break;
            default:
                cout << "Opcion no reconocida." << endl;
                break;
            }
        } while (op != 6);
    }

    cout << "Fin del Programa" << endl;
    return 0;
}
