#include "reporte.h"
#include "utilidades.h"
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <cstring>

namespace {
struct ConteoUsuario {
    char nombre[LONG_NOMBRE];
    int total;
};

int buscarConteo(const ConteoUsuario *conteos, int n, const char *nombre){
    for (int i = 0; i < n; ++i) {
        if (strcmp(conteos[i].nombre, nombre) == 0) {
            return i;
        }
    }
    return -1;
}

void ordenarBurbuja(ConteoUsuario *conteos, int n){
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            if (conteos[j].total < conteos[j + 1].total) {
                ConteoUsuario temp = conteos[j];
                conteos[j] = conteos[j + 1];
                conteos[j + 1] = temp;
            }
        }
    }
}
}

Reporte::Reporte(const Historial *h) : historial(h) {}

void Reporte::escribir(ostream &salida, const string &filtroUsuario) const{
    const char *algoritmos[3] = {"Cesar", "XOR", "Vigenere"};
    const char *modos[3] = {"Texto", "Archivo", "Binario"};
    int porAlgoritmo[3] = {0, 0, 0};
    int porModo[3] = {0, 0, 0};
    int total = 0;
    int exitosas = 0;
    time_t ultima = 0;

    int n = historial->getCantidad();
    ConteoUsuario *conteos = new ConteoUsuario[n > 0 ? n : 1];
    int numUsuarios = 0;

    for (int i = 0; i < n; ++i) {
        const Operacion &op = historial->obtener(i);
        if (!op.esDeUsuario(filtroUsuario)) {
            continue;
        }

        total++;
        if (op.exito) {
            exitosas++;
        }
        for (int k = 0; k < 3; ++k) {
            if (strcmp(op.algoritmo, algoritmos[k]) == 0) porAlgoritmo[k]++;
            if (strcmp(op.modo, modos[k]) == 0) porModo[k]++;
        }
        ultima = op.fecha;

        int pos = buscarConteo(conteos, numUsuarios, op.usuario);
        if (pos == -1) {
            copiarCadena(conteos[numUsuarios].nombre, LONG_NOMBRE, op.usuario);
            conteos[numUsuarios].total = 1;
            numUsuarios++;
        } else {
            conteos[pos].total++;
        }
    }

    salida << "\n==============================================" << endl;
    salida << "     REPORTE DE USO - CRIPTO MANAGER" << endl;
    salida << "==============================================" << endl;
    salida << "Generado: " << fechaATexto(time(nullptr)) << endl;
    salida << "Alcance: " << (filtroUsuario.empty() ? "Todos los usuarios" : "Usuario " + filtroUsuario) << endl;

    if (total == 0) {
        salida << "\nNo hay operaciones registradas." << endl;
        delete[] conteos;
        return;
    }

    salida << "\nTotal de operaciones: " << total << endl;
    salida << "Exitosas: " << exitosas << " | Con error: " << (total - exitosas) << endl;
    salida << "Tasa de exito: " << fixed << setprecision(1) << (exitosas * 100.0 / total) << "%" << endl;
    salida << "Ultima operacion: " << fechaATexto(ultima) << endl;

    salida << "\nOperaciones por algoritmo:" << endl;
    for (int k = 0; k < 3; ++k) {
        salida << "  " << left << setw(10) << algoritmos[k] << porAlgoritmo[k] << endl;
    }

    salida << "\nOperaciones por modo:" << endl;
    for (int k = 0; k < 3; ++k) {
        salida << "  " << left << setw(10) << modos[k] << porModo[k] << endl;
    }

    if (filtroUsuario.empty()) {
        ordenarBurbuja(conteos, numUsuarios);
        salida << "\nRanking de usuarios mas activos:" << endl;
        for (int i = 0; i < numUsuarios; ++i) {
            salida << "  " << (i + 1) << ". " << left << setw(20) << conteos[i].nombre
                   << conteos[i].total << " operaciones" << endl;
        }
    }

    delete[] conteos;
}

void Reporte::mostrar(const string &filtroUsuario) const{
    escribir(cout, filtroUsuario);
}

bool Reporte::guardar(const string &ruta, const string &filtroUsuario) const{
    filesystem::path carpeta = filesystem::path(ruta).parent_path();
    if (!carpeta.empty()) {
        filesystem::create_directories(carpeta);
    }

    ofstream archivo(ruta);
    if (!archivo.is_open()) {
        return false;
    }
    escribir(archivo, filtroUsuario);
    return archivo.good();
}
