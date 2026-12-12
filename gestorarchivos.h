#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H

#include <string>

using namespace std;

class GestorArchivos
{
private:
    string carpetaBase;

public:
    GestorArchivos(const string &carpeta = "datos");
    ~GestorArchivos();

    string rutaCompleta(const string &nombre) const;
    bool existe(const string &nombre) const;
    bool leerTexto(const string &nombre, string &contenido) const;
    bool escribirTexto(const string &nombre, const string &contenido) const;
    void listarDirectorio(const string &carpeta) const;
    bool seleccionarArchivo(string &ruta) const;
};

#endif // GESTORARCHIVOS_H