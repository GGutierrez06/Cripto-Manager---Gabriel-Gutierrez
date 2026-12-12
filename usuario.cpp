#include "usuario.h"
#include "utilidades.h"

Usuario::Usuario() : rol(ROL_USUARIO){
    copiarCadena(nombre, LONG_NOMBRE, "");
    copiarCadena(clave, LONG_CLAVE, "");
}

Usuario::Usuario(const string &nombreUsuario, const string &claveUsuario, Rol rolUsuario)
    : rol(rolUsuario){
    copiarCadena(nombre, LONG_NOMBRE, nombreUsuario);
    copiarCadena(clave, LONG_CLAVE, claveUsuario);
}

string Usuario::getNombre() const{
    return string(nombre);
}

Rol Usuario::getRol() const{
    return static_cast<Rol>(rol);
}

string Usuario::getRolTexto() const{
    return esAdmin() ? "Administrador" : "Usuario";
}

bool Usuario::esAdmin() const{
    return rol == ROL_ADMIN;
}

void Usuario::setRol(Rol nuevoRol){
    rol = nuevoRol;
}

bool Usuario::verificarClave(const string &claveIngresada) const{
    return string(clave) == claveIngresada;
}

void Usuario::guardar(ostream &salida) const{
    salida.write(nombre, LONG_NOMBRE);
    salida.write(clave, LONG_CLAVE);
    salida.write(reinterpret_cast<const char *>(&rol), sizeof(rol));
}

bool Usuario::cargar(istream &entrada){
    entrada.read(nombre, LONG_NOMBRE);
    entrada.read(clave, LONG_CLAVE);
    entrada.read(reinterpret_cast<char *>(&rol), sizeof(rol));
    nombre[LONG_NOMBRE - 1] = '\0';
    clave[LONG_CLAVE - 1] = '\0';
    return entrada.good();
}
