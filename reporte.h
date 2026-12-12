#ifndef REPORTE_H
#define REPORTE_H

#include <string>
#include <iostream>
#include "historial.h"

using namespace std;

class Reporte
{
private:
    const Historial *historial;

    void escribir(ostream &salida, const string &filtroUsuario) const;

public:
    Reporte(const Historial *h);

    void mostrar(const string &filtroUsuario) const;
    bool guardar(const string &ruta, const string &filtroUsuario) const;
};

#endif // REPORTE_H
