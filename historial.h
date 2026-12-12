#ifndef HISTORIAL_H
#define HISTORIAL_H

#include <string>
#include "operacion.h"

using namespace std;

class Historial
{
private:
    Operacion *operaciones;
    int cantidad;
    int capacidad;
    string rutaDatos;

    void ampliar();
    void cargar();

public:
    Historial(const string &rutaArchivo);
    ~Historial();

    Historial(const Historial &) = delete;
    Historial &operator=(const Historial &) = delete;

    void registrar(const Operacion &op);
    int getCantidad() const;
    const Operacion &obtener(int indice) const;

    void mostrar(const string &filtroUsuario) const;
};

#endif // HISTORIAL_H
