#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <string>
#include <ctime>

using namespace std;

void copiarCadena(char *destino, size_t tamDestino, const string &origen);

string fechaATexto(time_t fecha);

wstring cadenaAAncha(const string &texto);
string anchaACadena(const wstring &texto);

#endif // UTILIDADES_H
