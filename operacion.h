#ifndef OPERACION_H
#define OPERACION_H

#include <string>
#include <iostream>
#include <ctime>
#include "usuario.h"

using namespace std;

static const size_t LONG_ALGORITMO = 16;
static const size_t LONG_ACCION = 16;
static const size_t LONG_MODO = 16;
static const size_t LONG_ARCHIVO = 64;

struct Operacion
{
    char usuario[LONG_NOMBRE];
    char algoritmo[LONG_ALGORITMO];
    char accion[LONG_ACCION];
    char modo[LONG_MODO];
    char archivo[LONG_ARCHIVO];
    time_t fecha;
    bool exito;

    Operacion();
    Operacion(const string &usuarioOp, const string &algoritmoOp, const string &accionOp,const string &modoOp, const string &archivoOp, bool exitoOp);

    bool esDeUsuario(const string &filtro) const;
    string fechaTexto() const;

    void guardar(ostream &salida) const;
    bool cargar(istream &entrada);
};

#endif // OPERACION_H
