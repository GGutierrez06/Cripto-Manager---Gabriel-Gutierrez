#include "gestorarchivos.h"
#include "colores.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

GestorArchivos::GestorArchivos(const string &carpeta) : carpetaBase(carpeta){
    if (!filesystem::exists(carpetaBase)){
        filesystem::create_directories(carpetaBase);
    }
}

GestorArchivos::~GestorArchivos() {}

string GestorArchivos::rutaCompleta(const string &nombre) const{
    filesystem::path ruta = filesystem::path(carpetaBase) / filesystem::path(nombre).filename();
    return ruta.string();
}

bool GestorArchivos::existe(const string &nombre) const{
    return filesystem::exists(rutaCompleta(nombre));
}

bool GestorArchivos::leerTexto(const string &nombre, string &contenido) const{
    fstream archivo(rutaCompleta(nombre), ios::binary);
    if (!archivo.is_open()){
        return false;
    }

    stringstream buffer;
    buffer << archivo.rdbuf();
    contenido = buffer.str();
    return true;
}

bool GestorArchivos::escribirTexto(const string &nombre, const string &contenido) const{
    ofstream archivo(rutaCompleta(nombre), ios::binary);
    if (!archivo.is_open()){
        return false;
    }

    archivo << contenido;
    return true;
}

void GestorArchivos::listarDirectorio(const string &carpeta) const{
    setColor(NORMAL);
    cout << "\nDirectorio actual: " << carpeta << endl;
    cout << "  .. (volver a la carpeta anterior)" << endl;

    for (int vuelta = 0; vuelta < 2; ++vuelta) {
        bool buscarCarpetas = (vuelta == 0);
        error_code error;
        filesystem::directory_iterator it(carpeta, error), fin;

        while (!error && it != fin) {
            error_code errorTipo;
            if (it->is_directory(errorTipo) == buscarCarpetas) {
                try {
                    string nombre = it->path().filename().string();
                    if(buscarCarpetas){
                        setColor(NORMAL);
                        cout << "  [carpeta] ";
                    } else {
                        setColor(VERDE);
                        cout << "  ";
                    }
                    cout << nombre << endl;
                    setColor(NORMAL);
                } catch (const exception &) {
                }
            }
            it.increment(error);
        }
        if (error) {
            cout << "  (no se pudo leer esta carpeta)" << endl;
            break;
        }
    }
}

bool GestorArchivos::seleccionarArchivo(string &ruta) const{
    filesystem::path actual = filesystem::absolute(carpetaBase);

    while (true) {
        setColor(VERDE);
        listarDirectorio(actual.string());
        setColor(NORMAL);
        string nombre;
        cout << "Escriba un archivo o carpeta (ENTER para cancelar): ";
        getline(cin, nombre);

        if (nombre.empty()) {
            return false;
        }
        if (nombre == "..") {
            actual = actual.parent_path();
            system("cls");
            continue;
        }

        filesystem::path elegido = actual / nombre;
        error_code error;
        if (filesystem::is_directory(elegido, error)) {
            actual = elegido;
            system("cls");
        } else if (filesystem::is_regular_file(elegido, error)) {
            ruta = elegido.string();
            return true;
        } else {
            cout << "Error: no existe ese archivo o carpeta." << endl;
            cout << "Presione ENTER para continuar" << endl;
            string enter;
            getline(cin, enter);
        }
    }
}
