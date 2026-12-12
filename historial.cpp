#include "historial.h"
#include "colores.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iomanip>

Historial::Historial(const string &rutaArchivo)
    : operaciones(nullptr), cantidad(0), capacidad(8), rutaDatos(rutaArchivo){

    operaciones = new Operacion[capacidad];

    filesystem::path carpeta = filesystem::path(rutaDatos).parent_path();
    if (!carpeta.empty()) {
        filesystem::create_directories(carpeta);
    }

    cargar();
}

Historial::~Historial(){
    delete[] operaciones;
}

void Historial::ampliar(){
    int nuevaCapacidad = capacidad * 2;
    Operacion *nuevo = new Operacion[nuevaCapacidad];
    for (int i = 0; i < cantidad; ++i) {
        nuevo[i] = operaciones[i];
    }
    delete[] operaciones;
    operaciones = nuevo;
    capacidad = nuevaCapacidad;
}

void Historial::cargar(){
    ifstream archivo(rutaDatos, ios::binary);
    if (!archivo.is_open()) {
        return;
    }

    Operacion temporal;
    while (temporal.cargar(archivo)) {
        if (cantidad == capacidad) {
            ampliar();
        }
        operaciones[cantidad] = temporal;
        cantidad++;
    }
}

void Historial::registrar(const Operacion &op){
    if (cantidad == capacidad) {
        ampliar();
    }
    operaciones[cantidad] = op;
    cantidad++;

    ofstream archivo(rutaDatos, ios::binary | ios::app);
    if (archivo.is_open()) {
        op.guardar(archivo);
    }
}

int Historial::getCantidad() const{
    return cantidad;
}

const Operacion &Historial::obtener(int indice) const{
    return operaciones[indice];
}

void Historial::mostrar(const string &filtroUsuario) const{
    cout << "\n--- HISTORIAL DE OPERACIONES";
    if (!filtroUsuario.empty()) {
        cout << " DE '" << filtroUsuario << "'";
    }
    cout << " ---" << endl;

    cout << left << setw(21) << "Fecha" << setw(13) << "Usuario" << setw(10) << "Algoritmo"
         << setw(11) << "Accion" << setw(9) << "Modo" << setw(35) << "Archivo" << "Estado" << endl;

    int mostradas = 0;
    for (int i = 0; i < cantidad; ++i) {
        const Operacion &op = operaciones[i];
        if (!op.esDeUsuario(filtroUsuario)) {
            continue;
        }
        cout << left << setw(21) << op.fechaTexto()
             << setw(13) << op.usuario
             << setw(10) << op.algoritmo
             << setw(11) << op.accion
             << setw(9) << op.modo
             << setw(35) << op.archivo;
        if (op.exito) {
            setColor(VERDE);
            cout << "OK" << endl;
            setColor(NORMAL);
        } else {
            setColor(ROJO);
            cout << "ERROR" << endl;
            setColor(NORMAL);
        }
        mostradas++;
    }

    if (mostradas == 0) {
        cout << "  (sin operaciones registradas)" << endl;
    }
}
