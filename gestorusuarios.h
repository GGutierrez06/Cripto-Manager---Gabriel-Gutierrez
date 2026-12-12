#ifndef GESTORUSUARIOS_H
#define GESTORUSUARIOS_H

#include <string>
#include "usuario.h"

using namespace std;

class GestorUsuarios
{
private:
    Usuario **usuarios;
    int cantidad;
    int capacidad;
    string rutaDatos;
    bool adminPorDefecto;

    void ampliar();
    void cargar();
    bool guardar() const;
    void ordenarPorNombre();
    int contarAdmins() const;

public:
    GestorUsuarios(const string &rutaArchivo);
    ~GestorUsuarios();

    GestorUsuarios(const GestorUsuarios &) = delete;
    GestorUsuarios &operator=(const GestorUsuarios &) = delete;

    static bool nombreValido(const string &nombre);
    static bool claveValida(const string &clave);

    int getCantidad() const;
    bool seCreoAdminPorDefecto() const;

    int buscarIndice(const string &nombre) const;
    bool existe(const string &nombre) const;
    Usuario *autenticar(const string &nombre, const string &clave) const;

    bool registrar(const string &nombre, const string &clave, Rol rol);
    bool cambiarRol(const string &nombre, Rol nuevoRol);
    bool eliminar(const string &nombre);

    void listar();
    bool mostrarUsuario(const string &nombre) const;
};

#endif // GESTORUSUARIOS_H
