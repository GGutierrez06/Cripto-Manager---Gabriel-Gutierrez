#ifndef CESAR_H
#define CESAR_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Cesar
{

private:
    int desplazamiento;

    static bool leerTextoAncho(const string &ruta, wstring &contenido);
    static bool escribirTextoAncho(const string &ruta, const wstring &contenido);

protected:
    wstring alfabeto;

    wchar_t desplazarChar(wchar_t c, int desp) const;
    virtual wstring procesarTexto(const wstring &texto, int paso) const;
    bool procesarArchivo(const string &rutaEntrada, const string &rutaSalida, int paso) const;

public:
    Cesar(int desp);
    virtual ~Cesar();

    wstring cifrarTexto(const wstring &texto) const;
    wstring descifrarTexto(const wstring &texto) const;
    bool cifrar(const string &rutaEntrada, const string &rutaSalida) const;
    bool descifrarArchivo(const string &rutaEntrada, const string &rutaSalida) const;

    bool cifrarBinario(const string &rutaEntrada, const string &rutaSalida) const;
    bool descifrarBinario(const string &rutaEntrada, const string &rutaSalida) const;
};

#endif // CESAR_H
