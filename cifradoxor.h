#ifndef CIFRADOXOR_H
#define CIFRADOXOR_H

#include <string>

using namespace std;

class CifradoXor
{
private:
    char *clave;
    size_t tamClave;
    char *bloque;
    size_t tamBloque;

public:
    CifradoXor(const string &claveSecreta, size_t tamanoBloque = 1024);
    ~CifradoXor();

    CifradoXor(const CifradoXor &) = delete;
    CifradoXor &operator=(const CifradoXor &) = delete;

    bool procesarArchivo(const string &rutaEntrada, const string &rutaSalida);
};

#endif // CIFRADOXOR_H