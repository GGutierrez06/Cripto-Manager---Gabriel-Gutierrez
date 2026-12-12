#include "operacion.h"
#include "utilidades.h"

Operacion::Operacion() : fecha(0), exito(false){
    copiarCadena(usuario, LONG_NOMBRE, "");
    copiarCadena(algoritmo, LONG_ALGORITMO, "");
    copiarCadena(accion, LONG_ACCION, "");
    copiarCadena(modo, LONG_MODO, "");
    copiarCadena(archivo, LONG_ARCHIVO, "");
}

Operacion::Operacion(const string &usuarioOp, const string &algoritmoOp, const string &accionOp,
                     const string &modoOp, const string &archivoOp, bool exitoOp)
    : fecha(time(nullptr)), exito(exitoOp){
    copiarCadena(usuario, LONG_NOMBRE, usuarioOp);
    copiarCadena(algoritmo, LONG_ALGORITMO, algoritmoOp);
    copiarCadena(accion, LONG_ACCION, accionOp);
    copiarCadena(modo, LONG_MODO, modoOp);
    copiarCadena(archivo, LONG_ARCHIVO, archivoOp);
}

bool Operacion::esDeUsuario(const string &filtro) const{
    return filtro.empty() || filtro == string(usuario);
}

string Operacion::fechaTexto() const{
    return fechaATexto(fecha);
}

void Operacion::guardar(ostream &salida) const{
    salida.write(usuario, LONG_NOMBRE);
    salida.write(algoritmo, LONG_ALGORITMO);
    salida.write(accion, LONG_ACCION);
    salida.write(modo, LONG_MODO);
    salida.write(archivo, LONG_ARCHIVO);
    salida.write(reinterpret_cast<const char *>(&fecha), sizeof(fecha));
    salida.write(reinterpret_cast<const char *>(&exito), sizeof(exito));
}

bool Operacion::cargar(istream &entrada){
    entrada.read(usuario, LONG_NOMBRE);
    entrada.read(algoritmo, LONG_ALGORITMO);
    entrada.read(accion, LONG_ACCION);
    entrada.read(modo, LONG_MODO);
    entrada.read(archivo, LONG_ARCHIVO);
    entrada.read(reinterpret_cast<char *>(&fecha), sizeof(fecha));
    entrada.read(reinterpret_cast<char *>(&exito), sizeof(exito));

    usuario[LONG_NOMBRE - 1] = '\0';
    algoritmo[LONG_ALGORITMO - 1] = '\0';
    accion[LONG_ACCION - 1] = '\0';
    modo[LONG_MODO - 1] = '\0';
    archivo[LONG_ARCHIVO - 1] = '\0';
    return entrada.good();
}
