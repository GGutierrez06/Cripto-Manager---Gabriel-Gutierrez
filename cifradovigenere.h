#ifndef CIFRADOVIGENERE_H
#define CIFRADOVIGENERE_H

#include "cesar.h"

class CifradoVigenere : public Cesar
{
private:
    int *desplazamientos;
    size_t tam_clave;
    bool valida;

protected:
    wstring procesarTexto(const wstring &texto, int paso) const override;

public:
    CifradoVigenere(const wstring &claveSecreta);
    ~CifradoVigenere();

    CifradoVigenere(const CifradoVigenere &) = delete;
    CifradoVigenere &operator=(const CifradoVigenere &) = delete;

    bool claveValida() const;
};

#endif // CIFRADOVIGENERE_H
