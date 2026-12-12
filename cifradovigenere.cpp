#include "cifradovigenere.h"

CifradoVigenere::CifradoVigenere(const wstring &claveSecreta)
    : Cesar(1), tam_clave(claveSecreta.length()), valida(true){

    desplazamientos = new int[tam_clave > 0 ? tam_clave : 1];

    if (tam_clave == 0) {
        valida = false;
    }

    for (size_t i = 0; i < tam_clave; ++i) {
        size_t pos = alfabeto.find(claveSecreta[i]);
        if (pos == wstring::npos) {
            valida = false;
            desplazamientos[i] = 0;
        } else {
            desplazamientos[i] = static_cast<int>(pos);
        }
    }
}

CifradoVigenere::~CifradoVigenere(){
    delete[] desplazamientos;
}

bool CifradoVigenere::claveValida() const{
    return valida;
}

wstring CifradoVigenere::procesarTexto(const wstring &texto, int paso) const{
    wstring resultado = L"";
    size_t j = 0;

    for (size_t i = 0; i < texto.length(); ++i) {
        if (alfabeto.find(texto[i]) != wstring::npos) {
            resultado += desplazarChar(texto[i], paso * desplazamientos[j % tam_clave]);
            j++;
        } else {
            resultado += texto[i];
        }
    }
    return resultado;
}
