#include "gestorusuarios.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <cctype>

GestorUsuarios::GestorUsuarios(const string &rutaArchivo)
    : usuarios(nullptr), cantidad(0), capacidad(4), rutaDatos(rutaArchivo), adminPorDefecto(false){

    usuarios = new Usuario *[capacidad];

    filesystem::path carpeta = filesystem::path(rutaDatos).parent_path();
    if (!carpeta.empty()) {
        filesystem::create_directories(carpeta);
    }

    cargar();

    if (cantidad == 0) {
        registrar("admin", "admin123", ROL_ADMIN);
        adminPorDefecto = true;
    }
}

GestorUsuarios::~GestorUsuarios(){
    for (int i = 0; i < cantidad; ++i) {
        delete usuarios[i];
    }
    delete[] usuarios;
}

void GestorUsuarios::ampliar(){
    int nuevaCapacidad = capacidad * 2;
    Usuario **nuevo = new Usuario *[nuevaCapacidad];
    for (int i = 0; i < cantidad; ++i) {
        nuevo[i] = usuarios[i];
    }
    delete[] usuarios;
    usuarios = nuevo;
    capacidad = nuevaCapacidad;
}

void GestorUsuarios::cargar(){
    ifstream archivo(rutaDatos, ios::binary);
    if (!archivo.is_open()) {
        return;
    }

    Usuario temporal;
    while (temporal.cargar(archivo)) {
        if (cantidad == capacidad) {
            ampliar();
        }
        usuarios[cantidad] = new Usuario(temporal);
        cantidad++;
    }
}

bool GestorUsuarios::guardar() const{
    ofstream archivo(rutaDatos, ios::binary | ios::trunc);
    if (!archivo.is_open()) {
        return false;
    }

    for (int i = 0; i < cantidad; ++i) {
        usuarios[i]->guardar(archivo);
    }
    return archivo.good();
}

void GestorUsuarios::ordenarPorNombre(){
    for (int i = 0; i < cantidad - 1; ++i) {
        int menor = i;
        for (int j = i + 1; j < cantidad; ++j) {
            if (usuarios[j]->getNombre() < usuarios[menor]->getNombre()) {
                menor = j;
            }
        }
        if (menor != i) {
            Usuario *temp = usuarios[i];
            usuarios[i] = usuarios[menor];
            usuarios[menor] = temp;
        }
    }
}

int GestorUsuarios::contarAdmins() const{
    int total = 0;
    for (int i = 0; i < cantidad; ++i) {
        if (usuarios[i]->esAdmin()) {
            total++;
        }
    }
    return total;
}

bool GestorUsuarios::nombreValido(const string &nombre){
    if (nombre.length() < 3 || nombre.length() > 20) {
        return false;
    }
    for (size_t i = 0; i < nombre.length(); ++i) {
        unsigned char c = static_cast<unsigned char>(nombre[i]);
        if (!isalnum(c) && c != '_') {
            return false;
        }
    }
    return true;
}

bool GestorUsuarios::claveValida(const string &clave){
    return clave.length() >= 4 && clave.length() <= 30;
}

int GestorUsuarios::getCantidad() const{
    return cantidad;
}

bool GestorUsuarios::seCreoAdminPorDefecto() const{
    return adminPorDefecto;
}

int GestorUsuarios::buscarIndice(const string &nombre) const{
    for (int i = 0; i < cantidad; ++i) {
        if (usuarios[i]->getNombre() == nombre) {
            return i;
        }
    }
    return -1;
}

bool GestorUsuarios::existe(const string &nombre) const{
    return buscarIndice(nombre) != -1;
}

Usuario *GestorUsuarios::autenticar(const string &nombre, const string &clave) const{
    int pos = buscarIndice(nombre);
    if (pos != -1 && usuarios[pos]->verificarClave(clave)) {
        return usuarios[pos];
    }
    return nullptr;
}

bool GestorUsuarios::registrar(const string &nombre, const string &clave, Rol rol){
    if (!nombreValido(nombre) || !claveValida(clave) || existe(nombre)) {
        return false;
    }
    if (cantidad == capacidad) {
        ampliar();
    }
    usuarios[cantidad] = new Usuario(nombre, clave, rol);
    cantidad++;
    return guardar();
}

bool GestorUsuarios::cambiarRol(const string &nombre, Rol nuevoRol){
    int pos = buscarIndice(nombre);
    if (pos == -1) {
        return false;
    }

    if (usuarios[pos]->esAdmin() && nuevoRol != ROL_ADMIN && contarAdmins() <= 1) {
        return false;
    }
    usuarios[pos]->setRol(nuevoRol);
    return guardar();
}

bool GestorUsuarios::eliminar(const string &nombre){
    int pos = buscarIndice(nombre);
    if (pos == -1) {
        return false;
    }
    if (usuarios[pos]->esAdmin() && contarAdmins() <= 1) {
        return false;
    }

    delete usuarios[pos];
    for (int i = pos; i < cantidad - 1; ++i) {
        usuarios[i] = usuarios[i + 1];
    }
    cantidad--;
    return guardar();
}

void GestorUsuarios::listar(){
    ordenarPorNombre();

    cout << "\n--- USUARIOS REGISTRADOS (" << cantidad << ") ---" << endl;
    cout << left << setw(5) << "No." << setw(22) << "Usuario" << "Rol" << endl;
    for (int i = 0; i < cantidad; ++i) {
        cout << left << setw(5) << (i + 1)
        << setw(22) << usuarios[i]->getNombre()
        << usuarios[i]->getRolTexto() << endl;
    }
}

bool GestorUsuarios::mostrarUsuario(const string &nombre) const{
    int pos = buscarIndice(nombre);
    if (pos == -1) {
        return false;
    }
    cout << "Usuario: " << usuarios[pos]->getNombre()
         << " | Rol: " << usuarios[pos]->getRolTexto() << endl;
    return true;
}
