#ifndef CONVERSORBINARIO_H
#define CONVERSORBINARIO_H

#include <string>

using namespace std;

class ConversorBinario
{
public:
    static bool leerBytes(const string &ruta, string &bytes);
    static bool escribirBytes(const string &ruta, const string &bytes);

    static wstring bytesAHex(const string &bytes);
    static bool hexABytes(const wstring &hex, string &bytes);

private:
    static int valorHex(wchar_t c);
};

#endif // CONVERSORBINARIO_H
