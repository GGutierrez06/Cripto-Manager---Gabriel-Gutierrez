#include "colores.h"
#include "interfaz.h"
#include "cesar.h"
#include "cifradoxor.h"
#include "cifradovigenere.h"
#include "operacion.h"
#include "reporte.h"
#include "utilidades.h"
#include <filesystem>
#include <iostream>
#include <limits>

Interfaz::Interfaz() : sesion(nullptr)
{
    gestor = new GestorArchivos("datos");
    usuarios = new GestorUsuarios("sistema/usuarios.dat");
    historial = new Historial("sistema/historial.dat");
}

Interfaz::~Interfaz()
{
    delete sesion;
    delete historial;
    delete usuarios;
    delete gestor;
}

void Interfaz::imprimirError(const string &mensaje){
    setColor(ROJO);
    cout << "Error: " << mensaje << endl;
    setColor(NORMAL);
}

void Interfaz::imprimirRespuesta(const string &mensaje){
    setColor(VERDE);
    cout << mensaje << endl;
    setColor(NORMAL);
}

int Interfaz::leerEnteroValido(const string &mensaje){
    int input;
    cout << mensaje;

    while (true) {
        cin >> input;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            imprimirError("Entrada invalida, intente nuevamente.");
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return input;
    }
}

string Interfaz::leerLinea(const string &mensaje)
{
    string linea;
    cout << mensaje;
    getline(cin, linea);
    return linea;
}

wstring Interfaz::leerLineaAncha(const string &mensaje){
    return cadenaAAncha(leerLinea(mensaje));
}

bool Interfaz::pedirArchivos(string &entrada, string &salida){
    setColor(NEGRO, BLANCO);
    cout << "\nSeleccione el archivo de entrada." << endl;
    setColor(NORMAL);
    if (!gestor->seleccionarArchivo(entrada)) {
        return false;
    }
    cout << "Archivo seleccionado: " << entrada << endl;

    string nombre = leerLinea("Nombre del archivo de salida (se guarda en la misma carpeta): ");
    filesystem::path soloNombre = filesystem::path(nombre).filename();
    if (soloNombre.empty() || soloNombre == "." || soloNombre == "..") {
        imprimirError("nombre de salida no valido.");
        leerLinea("Presione ENTER para continuar");
        return false;
    }

    filesystem::path rutaSalida = filesystem::path(entrada).parent_path() / soloNombre;
    error_code error;
    if (filesystem::equivalent(entrada, rutaSalida, error)) {
        imprimirError("La salida no puede ser el mismo archivo de entrada.");
        leerLinea("Presione ENTER para continuar");
        return false;
    }
    salida = rutaSalida.string();
    return true;
}

void Interfaz::registrarOperacion(const string &algoritmo, const string &accion, const string &modo, const string &archivo, bool exito){
    if (sesion == nullptr) {
        return;
    }
    Operacion op(sesion->getNombre(), algoritmo, accion, modo, archivo, exito);
    historial->registrar(op);
    leerLinea("Presione ENTER para continuar");
}

bool Interfaz::iniciarSesion(){
    string nombre = leerLinea("Usuario: ");
    string clave = leerLinea("Clave: ");

        Usuario *encontrado = usuarios->autenticar(nombre, clave);
    if (encontrado != nullptr) {
        sesion = new Usuario(*encontrado);
        imprimirRespuesta("\nBienvenido"+sesion->getNombre()+" ("+sesion->getRolTexto()+")");
        return true;
    }
    imprimirError("Usuario o clave incorrectos, intente nuevamente.");
    return false;
}

void Interfaz::cerrarSesion(){
    if (sesion != nullptr) {
        imprimirRespuesta("Sesion cerrada. Hasta pronto, "+sesion->getNombre()+".");
        delete sesion;
        sesion = nullptr;
    }
}

bool Interfaz::pantallaInicio(){
    int op = 0;
    do {
        system("cls");
        setColor(VERDE);
        cout << banner << endl;
        setColor(NORMAL);
        if (usuarios->seCreoAdminPorDefecto()) {
            cout << "(Primer uso: usuario 'admin', clave 'admin123')" << endl;
        }
        cout << "1. Iniciar sesion" << endl;
        cout << "2. Registrarse" << endl;
        cout << "3. Salir" << endl;
        op = leerEnteroValido("Seleccione una opcion: ");

        switch (op) {
        case 1:
            if (iniciarSesion()) {
                return true;
            }
            break;
        case 2:
            crearUsuario(false);
            break;
        case 3:
            return false;
        default:
            cout << "Opcion no reconocida." << endl;
            break;
        }
        if(op != 3){
            leerLinea("Presione ENTER para continuar. ");
        }
    } while (true);
}

void Interfaz::crearUsuario(bool elegirRol){
    string nombre = leerLinea("Nombre de usuario (3-20 letras, numeros o _): ");
    if (!GestorUsuarios::nombreValido(nombre)) {
        imprimirError("nombre invalido");
        return;
    }
    if (usuarios->existe(nombre)) {
        imprimirError("ese usuario ya existe");
        return;
    }

    string clave = leerLinea("Clave (4 a 30 caracteres): ");
    if (!GestorUsuarios::claveValida(clave)) {
        imprimirError("la clave debe tener entre 4 y 30 caracters");
        return;
    }
    string confirmacion = leerLinea("Confirme la clave: ");
    if (clave != confirmacion) {
        imprimirError("las claves no coinciden");
        return;
    }

    Rol rol = ROL_USUARIO;
    if (elegirRol) {
        int opcion = leerEnteroValido("Rol (1. Usuario, 2. Administrador): ");
        if (opcion != 1 && opcion != 2) {
            imprimirError("rol no valido");
            return;
        }
        rol = (opcion == 2) ? ROL_ADMIN : ROL_USUARIO;
    }

    if (usuarios->registrar(nombre, clave, rol)) {
        imprimirRespuesta("Usuario '"+nombre+"' creadoCorrectamente.");
    } else {
        imprimirError("no se pudo guardar el usuario");
    }
}


Cesar *Interfaz::crearCifrador(bool vigenere){
    if (!vigenere) {
        int desp = leerEnteroValido("Desplazamiento (puede ser negativo): ");
        return new Cesar(desp);
    }

    wstring clave = leerLineaAncha("Clave secreta: ");
    CifradoVigenere *cifrador = new CifradoVigenere(clave);
    if (!cifrador->claveValida()) {
        imprimirError("la clave no puede estar vacia y solo puede usar letras, numeros, espacio y signos basicos.");
        delete cifrador;
        return nullptr;
    }
    return cifrador;
}

void Interfaz::procesarTexto(bool vigenere, bool cifrar){
    Cesar *cifrador = crearCifrador(vigenere);
    if (cifrador == nullptr) {
        return;
    }

    wstring texto = leerLineaAncha("Texto: ");
    wstring resultado = cifrar ? cifrador->cifrarTexto(texto) : cifrador->descifrarTexto(texto);
    imprimirRespuesta("Resultado: "+anchaACadena(resultado));

    registrarOperacion(vigenere ? "Vigenere" : "Cesar", cifrar ? "Cifrar" : "Descifrar", "Texto", "-", true);
    delete cifrador;
}

void Interfaz::procesarArchivo(bool vigenere, bool cifrar){
    string entrada, salida;
    if (!pedirArchivos(entrada, salida)) {
        return;
    }

    Cesar *cifrador = crearCifrador(vigenere);
    if (cifrador == nullptr) {
        return;
    }

    bool ok = cifrar ? cifrador->cifrar(entrada, salida) : cifrador->descifrarArchivo(entrada, salida);

    if (ok) {
        imprimirRespuesta("Listo. Guardado en: "+salida);
    }
    registrarOperacion(vigenere ? "Vigenere" : "Cesar", cifrar ? "Cifrar" : "Descifrar", "Archivo", filesystem::path(entrada).filename().string(), ok);
    delete cifrador;
}

void Interfaz::procesarBinario(bool vigenere, bool cifrar){
    if (cifrar) {
        setColor(VERDE);
        cout << "El binario se convierte a texto hexadecimal, se cifra y se guarda como archivo de texto." << endl;
        setColor(NORMAL);
    } else {
        setColor(VERDE);
        cout << "Se descifra el archivo y se reconstruye el binario original." << endl;
        cout << "Sugerencia: escriba la salida con su extension original (ej. foto.png)." << endl;
        setColor(NORMAL);
    }

    string entrada, salida;
    if (!pedirArchivos(entrada, salida)) {
        return;
    }

    Cesar *cifrador = crearCifrador(vigenere);
    if (cifrador == nullptr) {
        return;
    }

    bool ok = cifrar ? cifrador->cifrarBinario(entrada, salida) : cifrador->descifrarBinario(entrada, salida);

    if (ok) {
        imprimirRespuesta("Listo. Guardado en: "+salida);
    }
    registrarOperacion(vigenere ? "Vigenere" : "Cesar", cifrar ? "Cifrar" : "Descifrar", "Binario", filesystem::path(entrada).filename().string(), ok);
    delete cifrador;
}

void Interfaz::menuCesarVigenere(bool vigenere){
    int op = 0;
    do {
        system("cls");
        setColor(VERDE);
        cout << (vigenere ? "\n--- CIFRADO VIGENERE ---" : "\n--- CIFRADO CESAR ---") << endl;
        setColor(NORMAL);
        cout << "1. Cifrar texto" << endl;
        cout << "2. Descifrar texto" << endl;
        cout << "3. Cifrar archivo de texto" << endl;
        cout << "4. Descifrar archivo de texto" << endl;
        cout << "5. Cifrar archivo binario" << endl;
        cout << "6. Descifrar archivo binario" << endl;
        cout << "7. Volver" << endl;
        op = leerEnteroValido("Seleccione una opcion: ");

        system("cls");
        switch (op) {
        case 1:{
            procesarTexto(vigenere, true);
            break;
        }
        case 2:{
            procesarTexto(vigenere, false);
            break;
        }
        case 3:{
            procesarArchivo(vigenere, true);
            break;
        }
        case 4:{
            procesarArchivo(vigenere, false);
            break;
        }
        case 5:{
            procesarBinario(vigenere, true);
            break;
        }
        case 6:{
            procesarBinario(vigenere, false);
            break;
        }
        case 7:{
            break;
        }
        default:{
            cout << "Opcion no reconocida." << endl;
            break;
        }
        }
    } while (op != 7);
}

void Interfaz::menuCesar(){
    menuCesarVigenere(false);
}

void Interfaz::menuVigenere(){
    menuCesarVigenere(true);
}

void Interfaz::menuXor(){
    system("cls");
    setColor(VERDE);
    cout << "\n--- CIFRADO XOR ---" << endl;
    cout << "(La misma operacion cifra y descifra, usando la misma clave)" << endl;
    setColor(NORMAL);

    string entrada, salida;
    if (!pedirArchivos(entrada, salida)){
        return;
    }

    string clave = leerLinea("Clave secreta: ");
    if (clave.empty()) {
        imprimirError("la clave no puede estar vacia.");
        return;
    }

    CifradoXor cifrador(clave, 1024);
    bool ok = cifrador.procesarArchivo(entrada, salida);
    if (ok) {
        setColor(VERDE);
        cout << "Listo. Guardado en: " << salida << endl;
        setColor(NORMAL);
    } else {

        cout << "Error al procesar el archivo." << endl;
        setColor(NORMAL);
    }
    registrarOperacion("XOR", "Procesar", "Binario", filesystem::path(entrada).filename().string(), ok);
}

void Interfaz::generarReporte(){
    string filtro = sesion->esAdmin() ? "" : sesion->getNombre();
    string ruta = "reportes/reporte_" + (filtro.empty() ? string("general") : filtro) + ".txt";

    Reporte reporte(historial);
    reporte.mostrar(filtro);
    if (reporte.guardar(ruta, filtro)) {
        imprimirRespuesta("\nReporte guardado en: "+ruta);
    } else {
        imprimirError("No se pudo guardar el reporte en archivo.");
    }
}

void Interfaz::menuHistorial(){
    int op = 0;
    do {
        system("cls");
        setColor(VERDE);
        cout << "\n--- HISTORIAL Y REPORTES ---" << endl;
        setColor(NORMAL);
        cout << "1. Ver mi historial" << endl;
        cout << "2. Ver historial completo (solo administradores)" << endl;
        cout << "3. Buscar historial por usuario (solo administradores)" << endl;
        cout << "4. Generar reporte y estadisticas" << endl;
        cout << "5. Volver" << endl;
        op = leerEnteroValido("Seleccione una opcion: ");

        system("cls");
        switch (op) {
        case 1:
            historial->mostrar(sesion->getNombre());
            break;
        case 2:
            if (sesion->esAdmin()) {
                historial->mostrar("");
            } else {
                imprimirError("Acceso denegado - requiere el rol de Administrador");
            }
            break;
        case 3:
            if (sesion->esAdmin()) {
                string nombre = leerLinea("Usuario a buscar: ");
                if (usuarios->existe(nombre)) {
                    historial->mostrar(nombre);
                } else {
                    imprimirError("Ese usuario no existe");
                }
            } else {
                imprimirError("Acceso denegado - requiere el rol de Administrador");
            }
            break;
        case 4:
            generarReporte();
            break;
        case 5:
            break;
        default:
            cout << "Opcion no reconocida." << endl;
            break;
        }
        if (op != 5) {
            leerLinea("Presione ENTER para continuar");
        }
    } while (op != 5);
}

void Interfaz::cambiarRolUsuario(){
    string nombre = leerLinea("Usuario a modificar: ");
    if (!usuarios->existe(nombre)) {
        imprimirError("ese usuario no existe");
        return;
    }

    int opcion = leerEnteroValido("Nuevo rol (1. Usuario, 2. Administrador): ");
    if (opcion != 1 && opcion != 2) {
        imprimirError("rol no valido");
        return;
    }

    Rol nuevo = (opcion == 2) ? ROL_ADMIN : ROL_USUARIO;
    if (usuarios->cambiarRol(nombre, nuevo)) {
        imprimirRespuesta("Rol actualizado");
    } else {
        imprimirError("Debe quedar al menos un administrador");
    }
}

void Interfaz::eliminarUsuario(){
    string nombre = leerLinea("Usuario a eliminar: ");
    if (!usuarios->existe(nombre)) {

        imprimirError("ese usuario no existe");
        return;
    }
    if (nombre == sesion->getNombre()) {
        imprimirError("no puede eliminar su propio usuario mientras tiene la sesion abierta.");
        return;
    }

    setColor(NEGRO, BLANCO);
    string confirmacion = leerLinea("Escriba SI para confirmar la eliminacion: ");
    setColor(NORMAL);
    if (confirmacion != "SI") {
        cout << "Operacion cancelada." << endl;
        return;
    }

    if (usuarios->eliminar(nombre)) {
        imprimirRespuesta("Usuario eliminado");
    } else {
        imprimirError("debe quedar al menos un administrador.");
    }
}

void Interfaz::menuAdministracion(){
    if (!sesion->esAdmin()) {
        imprimirError("Acceso denegado - requiere rol de Administrador.");
        leerLinea("Presione Enter para continuar");
        return;
    }

    int op = 0;
    do {
        system("cls");
        setColor(VERDE);
        cout << "\n--- ADMINISTRACION DE USUARIOS ---" << endl;
        setColor(NORMAL);
        cout << "1. Listar usuarios" << endl;
        cout << "2. Crear usuario" << endl;
        cout << "3. Buscar usuario" << endl;
        cout << "4. Cambiar rol" << endl;
        cout << "5. Eliminar usuario" << endl;
        cout << "6. Volver" << endl;
        op = leerEnteroValido("Seleccione una opcion: ");

        system("cls");
        switch (op) {
        case 1:
            usuarios->listar();
            break;
        case 2:
            crearUsuario(true);
            break;
        case 3: {
            string nombre = leerLinea("Usuario a buscar: ");
            if (!usuarios->mostrarUsuario(nombre)) {
                cout << "No se encontro ese usuario." << endl;
            }
            break;
        }
        case 4:
            cambiarRolUsuario();
            break;
        case 5:
            eliminarUsuario();
            break;
        case 6:
            break;
        default:
            cout << "Opcion no reconocida." << endl;
            break;
        }
        if(op != 6){
            leerLinea("Presione ENTER para continuar");
        }
    } while (op != 6);
}

void Interfaz::mostrarMenuPrincipal()
{
    setColor(VERDE);
    cout << banner << endl;
    setColor(NORMAL);
    cout << "Sesion: " << sesion->getNombre() << " (" << sesion->getRolTexto() << ")" << endl;
    cout << "Opciones disponibles: " << endl;
    cout << "1. Cifrado Cesar" << endl;
    cout << "2. Cifrado XOR con Clave" << endl;
    cout << "3. Cifrado Vigenere" << endl;
    cout << "4. Historial y reportes" << endl;
    cout << "5. Administracion de usuarios (solo administradores)" << endl;
    cout << "6. Cerrar sesion" << endl;
}
