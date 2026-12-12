#include "cesar.h"
#include "conversorbinario.h"
#include <sstream>

Cesar::Cesar(int desp) : desplazamiento(desp){
    alfabeto = L"ABCDEFGHIJKLMNÑOPQRSTUVWXYZabcdefghijklmnñopqrstuvwxyzÁÉÍÓÚáéíóúÜü0123456789 .,;:¿?¡!-";
}

Cesar::~Cesar() {}

wchar_t Cesar::desplazarChar(wchar_t c, int desp) const{
    size_t pos = alfabeto.find(c);
    if (pos != wstring::npos) {
        int n = alfabeto.length();
        int nuevaPos = ((static_cast<int>(pos) + desp) % n + n) % n;
        return alfabeto[nuevaPos];
    }
    return c;
}

wstring Cesar::procesarTexto(const wstring &texto, int paso) const {
    wstring resultado = L"";
    for (size_t i = 0; i < texto.length(); ++i) {
        resultado += desplazarChar(texto[i],paso);
    }
    return resultado;
}

bool Cesar::procesarArchivo(const string &rutaEntrada, const string &rutaSalida, int paso) const{

    wifstream entrada(rutaEntrada);
    wofstream salida(rutaSalida);

    if (!entrada.is_open() || !salida.is_open()) {
        wcout << L"Error: No se pudo abrir el archivo de entrada o salida." << endl;
        return false;
    }

    wstring linea;
    while (getline(entrada, linea)) {
        salida << procesarTexto(linea, paso) << L"\n";
    }

    entrada.close();
    salida.close();
    return true;
}

wstring Cesar::cifrarTexto(const wstring &texto) const{
    return procesarTexto(texto, desplazamiento);
}
wstring Cesar::descifrarTexto(const wstring &texto) const{
    return procesarTexto(texto, -desplazamiento);
}

bool Cesar::cifrar(const string &rutaEntrada, const string &rutaSalida) const{
    return procesarArchivo(rutaEntrada, rutaSalida, desplazamiento);
}
bool Cesar::descifrarArchivo(const string &rutaEntrada, const string &rutaSalida) const{
    return procesarArchivo(rutaEntrada, rutaSalida, -desplazamiento);
}

bool Cesar::leerTextoAncho(const string &ruta, wstring &contenido){
    wifstream archivo(ruta);
    if (!archivo.is_open()){
        return false;
    }

    wstringstream buffer;
    buffer << archivo.rdbuf();
    contenido = buffer.str();
    return true;
}

bool Cesar::escribirTextoAncho(const string &ruta, const wstring &contenido){
    wofstream archivo(ruta);
    if (!archivo.is_open()){
        return false;
    }

    archivo << contenido;
    return archivo.good();
}

bool Cesar::cifrarBinario(const string &rutaEntrada, const string &rutaSalida) const{
    string bytes;
    if (!ConversorBinario::leerBytes(rutaEntrada, bytes)) {
        wcout << L"Error: No se pudo leer el archivo binario de entrada." << endl;
        return false;
    }

    wstring hex = ConversorBinario::bytesAHex(bytes);
    wstring cifrado = procesarTexto(hex, desplazamiento);

    if (!escribirTextoAncho(rutaSalida, cifrado)) {
        wcout << L"Error: No se pudo escribir el archivo de salida." << endl;
        return false;
    }
    return true;
}

bool Cesar::descifrarBinario(const string &rutaEntrada, const string &rutaSalida) const{
    wstring cifrado;
    if (!leerTextoAncho(rutaEntrada, cifrado)) {
        wcout << L"Error: No se pudo leer el archivo cifrado de entrada." << endl;
        return false;
    }

    while (!cifrado.empty() && (cifrado.back() == L'\n' || cifrado.back() == L'\r')) {
        cifrado.pop_back();
    }

    wstring hex = procesarTexto(cifrado, -desplazamiento);
    string bytes;
    if (!ConversorBinario::hexABytes(hex, bytes)) {
        wcout << L"Error: clave incorrecta o el archivo no es un binario cifrado por este programa." << endl;
        return false;
    }

    if (!ConversorBinario::escribirBytes(rutaSalida, bytes)) {
        wcout << L"Error: No se pudo escribir el archivo binario de salida." << endl;
        return false;
    }
    return true;
}
