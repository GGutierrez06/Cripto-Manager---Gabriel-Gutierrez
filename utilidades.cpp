#include "utilidades.h"
#include <cstdlib>

void copiarCadena(char *destino, size_t tamDestino, const string &origen){
    for (size_t i = 0; i < tamDestino; ++i) {
        destino[i] = '\0';
    }
    for (size_t i = 0; i < tamDestino - 1 && i < origen.length(); ++i) {
        destino[i] = origen[i];
    }
}

string fechaATexto(time_t fecha){
    char buffer[32];
    tm *info = localtime(&fecha);
    if (info == nullptr) {
        return "fecha invalida";
    }
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", info);
    return string(buffer);
}

wstring cadenaAAncha(const string &texto){
    size_t n = mbstowcs(nullptr, texto.c_str(), 0);
    if (n == static_cast<size_t>(-1)) {
        wstring resultado = L"";
        for (size_t i = 0; i < texto.length(); ++i) {
            resultado += static_cast<wchar_t>(static_cast<unsigned char>(texto[i]));
        }
        return resultado;
    }
    wstring resultado(n, L'\0');
    mbstowcs(&resultado[0], texto.c_str(), n);
    return resultado;
}

string anchaACadena(const wstring &texto){
    size_t n = wcstombs(nullptr, texto.c_str(), 0);
    if (n == static_cast<size_t>(-1)) {
        string resultado = "";
        for (size_t i = 0; i < texto.length(); ++i) {
            resultado += (texto[i] < 128) ? static_cast<char>(texto[i]) : '?';
        }
        return resultado;
    }
    string resultado(n, '\0');
    wcstombs(&resultado[0], texto.c_str(), n);
    return resultado;
}
