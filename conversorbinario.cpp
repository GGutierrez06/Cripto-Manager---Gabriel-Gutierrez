#include "conversorbinario.h"
#include <fstream>
#include <sstream>

bool ConversorBinario::leerBytes(const string &ruta, string &bytes){
    ifstream archivo(ruta, ios::binary);
    if (!archivo.is_open()){
        return false;
    }

    stringstream buffer;
    buffer << archivo.rdbuf();
    bytes = buffer.str();
    return true;
}

bool ConversorBinario::escribirBytes(const string &ruta, const string &bytes){
    ofstream archivo(ruta, ios::binary);
    if (!archivo.is_open()){
        return false;
    }

    archivo.write(bytes.data(), bytes.size());
    return archivo.good();
}

wstring ConversorBinario::bytesAHex(const string &bytes){
    const wchar_t digitos[] = L"0123456789abcdef";
    wstring hex = L"";

    for (size_t i = 0; i < bytes.length(); ++i) {
        unsigned char b = static_cast<unsigned char>(bytes[i]);
        hex += digitos[b >> 4];
        hex += digitos[b & 0x0F];
    }
    return hex;
}

int ConversorBinario::valorHex(wchar_t c){
    if (c >= L'0' && c <= L'9') return c - L'0';
    if (c >= L'a' && c <= L'f') return c - L'a' + 10;
    if (c >= L'A' && c <= L'F') return c - L'A' + 10;
    return -1;
}

bool ConversorBinario::hexABytes(const wstring &hex, string &bytes){
    if (hex.length() % 2 != 0){
        return false;
    }

    bytes = "";
    for (size_t i = 0; i < hex.length(); i += 2) {
        int alto = valorHex(hex[i]);
        int bajo = valorHex(hex[i + 1]);
        if (alto < 0 || bajo < 0){
            return false;
        }
        bytes += static_cast<char>((alto << 4) | bajo);
    }
    return true;
}
