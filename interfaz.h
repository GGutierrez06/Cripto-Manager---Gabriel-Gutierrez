#ifndef INTERFAZ_H
#define INTERFAZ_H

#include <string>
#include "gestorarchivos.h"
#include "gestorusuarios.h"
#include "historial.h"
#include "usuario.h"
#include "cesar.h"

using namespace std;

class Interfaz
{
private:
    GestorArchivos *gestor;
    GestorUsuarios *usuarios;
    Historial *historial;
    Usuario *sesion;


    bool pedirArchivos(string &entrada, string &salida);
    wstring leerLineaAncha(const string &mensaje);
    void registrarOperacion(const string &algoritmo, const string &accion, const string &modo, const string &archivo, bool exito);


    Cesar *crearCifrador(bool vigenere);
    void procesarTexto(bool vigenere, bool cifrar);
    void procesarArchivo(bool vigenere, bool cifrar);
    void procesarBinario(bool vigenere, bool cifrar);
    void menuCesarVigenere(bool vigenere);

    bool iniciarSesion();
    void crearUsuario(bool elegirRol);
    void cambiarRolUsuario();
    void eliminarUsuario();
    void generarReporte();

public:
    Interfaz();
    ~Interfaz();

    Interfaz(const Interfaz &) = delete;
    Interfaz &operator=(const Interfaz &) = delete;

    int leerEnteroValido(const string &mensaje);
    string leerLinea(const string &mensaje);

    bool pantallaInicio();
    void cerrarSesion();

    void mostrarMenuPrincipal();
    void menuCesar();
    void menuXor();
    void menuVigenere();
    void menuHistorial();
    void menuAdministracion();

    void imprimirError(const string &mensaje);
    void imprimirRespuesta(const string &mensaje);

    string banner = R"(========================================================================
   ___       _       _          __  __
  / __\ _ __(_)_ __ | |_ ___   |  \/  | __ _ _ __   __ _  __ _  ___ _ __
 / /   | '__| | '_ \| __/ _ \  | |\/| |/ _` | '_ \ / _` |/ _` |/ _ \ '__|
/ /___ | |  | | |_) | || (_) | | |  | | (_| | | | | (_| | (_| |  __/ |
\____/ |_|  |_| .__/ \__\___/  |_|  |_|\__,_|_| |_|\__,_|\__, |\___|_|
              |_|                                        |___/
========================================================================
    )";
};

#endif // INTERFAZ_H
