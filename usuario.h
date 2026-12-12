#ifndef USUARIO_H
#define USUARIO_H

#include <string>
#include <iostream>

using namespace std;

static const size_t LONG_NOMBRE = 32;
static const size_t LONG_CLAVE = 32;

enum Rol { ROL_USUARIO = 0, ROL_ADMIN = 1 };

class Usuario
{
private:
    char nombre[LONG_NOMBRE];
    char clave[LONG_CLAVE];
    int rol;

public:
    Usuario();
    Usuario(const string &nombreUsuario, const string &clave, Rol rolUsuario);

    string getNombre() const;
    Rol getRol() const;
    string getRolTexto() const;
    bool esAdmin() const;
    void setRol(Rol nuevoRol);
    bool verificarClave(const string &clave) const;

    void guardar(ostream &salida) const;
    bool cargar(istream &entrada);
};

#endif // USUARIO_H
