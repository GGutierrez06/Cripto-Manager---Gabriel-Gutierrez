#include "cifradoxor.h"
#include <fstream>

CifradoXor::CifradoXor(const string &claveSecreta, size_t tamanoBloque)
    : tamClave(claveSecreta.length()), tamBloque(tamanoBloque){
    clave = new char[tamClave];
    for (size_t i = 0; i < tamClave; ++i) {
        clave[i] = claveSecreta[i];
    }
    bloque = new char[tamBloque];
}

CifradoXor::~CifradoXor(){
    delete[] clave;
    delete[] bloque;
}

bool CifradoXor::procesarArchivo(const string &rutaEntrada, const string &rutaSalida){
    if (tamClave == 0){
        return false;
    }

    ifstream entrada(rutaEntrada, ios::binary);
    ofstream salida(rutaSalida  , ios::binary);
    if (!entrada.is_open() || !salida.is_open()){
        return false;
    }

    size_t pos = 0;
    while (entrada.read(bloque, tamBloque) || entrada.gcount() > 0) {
        streamsize leidos = entrada.gcount();
        for (streamsize i = 0; i < leidos; ++i) {
            bloque[i] ^= clave[pos % tamClave];
            pos++;
        }
        salida.write(bloque, leidos);
    }
    return true;
}