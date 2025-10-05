#include <iostream>      // Para entrada/salida estándar (cin, cout)
#include <fstream>       // Para manejar archivos (ifstream, ofstream)
#include <string>        // Para usar std::string
#include <unordered_map> // Para mapa de usuarios (clave: cédula, valor: Usuario)
#include <stdexcept>     // Para excepciones como std::runtime_error
#include <sstream>       // Para std::istringstream y std::ostringstream
#include <iomanip>       // Para std::fixed y std::setprecision en saldos
#include <cctype>        // Para isspace
#include <ctime>         // Para time y ctime

using namespace std; // Para evitar std:: en todo el código

// Clave fija para encriptación XOR (puede ser mejorada en futuras versiones con algo más seguro)
// Explicación: Esta es una clave secreta usada para encriptar claves de usuarios y logs.
// En un sistema real, no hardcodear; leer de config o derivar de password.
const string CLAVE_ENCRIPTACION = "claveadmin123";

// Función para encriptar/desencriptar una cadena usando XOR simple con la clave
// Explicación paso a paso para principiantes:
// XOR es una operación bitwise que cambia bits: 0^0=0, 0^1=1, 1^0=1, 1^1=0.
// Como XOR con la misma clave revierte (encriptar == desencriptar), usamos la misma función.
// 1. Crea una copia del string de entrada.
// 2. Para cada carácter en el string, XOR con el carácter correspondiente de la clave (cíclico si clave más corta).
// 3. Retorna el string modificado.
// Nota: Esto es encriptación simple, no segura para producción (usa AES o similar).
string encriptarDesencriptar(const string &datos, const string &clave)
{
    string resultado = datos; // Copia de los datos
    for (size_t i = 0; i < datos.size(); ++i)
    {                                                      // Itera sobre cada carácter
        resultado[i] = datos[i] ^ clave[i % clave.size()]; // XOR con clave cíclica
    }
    return resultado;
}

// Función para leer el contenido completo de un archivo como string
// Explicación: Abre el archivo en modo texto, lee todo el buffer y lo convierte a string.
// Útil para leer sudo.txt o logs.
string leerArchivo(const string &nombreArchivo)
{
    ifstream archivo(nombreArchivo); // Abre archivo para lectura
    if (!archivo)
    { // Verifica si se abrió correctamente
        throw runtime_error("No se pudo abrir el archivo: " + nombreArchivo);
    }
    ostringstream ss;      // Stream para construir el string
    ss << archivo.rdbuf(); // Lee todo el archivo al stream
    return ss.str();       // Convierte a string
}

// Función para escribir un string a un archivo (sobrescribe si existe)
// Explicación: Abre en modo texto para escritura, escribe el string completo.
// Si falla, lanza excepción.
void escribirArchivo(const string &nombreArchivo, const string &datos)
{
    ofstream archivo(nombreArchivo); // Abre/sobrescribe archivo
    if (!archivo)
    {
        throw runtime_error("No se pudo escribir el archivo: " + nombreArchivo);
    }
    archivo << datos; // Escribe el string
}

// Función para agregar una línea a un archivo de log (append, no sobrescribe)
// Explicación: Abre en modo append (agrega al final), escribe la línea.
// Si falla, solo advierte (no crash).
void agregarLog(const string &nombreArchivo, const string &linea)
{
    ofstream archivo(nombreArchivo, ios::app); // Modo append
    if (!archivo)
    {
        cerr << "Advertencia: No se pudo escribir en el log: " << nombreArchivo << endl;
        return;
    }
    archivo << linea << endl; // Agrega línea con salto
}

// Encripta una línea de log usando la clave de encriptación
// Explicación: Agrega timestamp actual, concatena con la línea, luego encripta.
// Usa std::time para timestamp simple (mejorar con <chrono> en C++11+).
string encriptarLog(const string &linea, const string &clave)
{
    // Obtener tiempo actual
    time_t ahora = time(nullptr);
    string timestamp = ctime(&ahora);                   // Formato: "Wed Jun 30 21:49:08 1993\n"
    timestamp.pop_back();                               // Remueve el \n al final
    string lineaCompleta = timestamp + ": " + linea;    // Concatena
    return encriptarDesencriptar(lineaCompleta, clave); // Encripta
}

// Clase para representar un usuario del sistema
// Explicación: Estructura simple con cédula (ID), clave encriptada, y saldo.
// Constructor por defecto y con parámetros.
class Usuario
{
public:
    string cedula;          // Identificador único (cédula)
    string claveEncriptada; // Clave del usuario encriptada
    double saldo;           // Saldo en COP (double para precisión decimal)

    // Constructor por defecto: saldo 0
    Usuario() : saldo(0.0) {}

    // Constructor con parámetros
    Usuario(const string &c, const string &clave, double s)
        : cedula(c), claveEncriptada(clave), saldo(s) {}
};

// Carga usuarios desde archivo usuarios.txt (formato: cedula clave_encriptada saldo por línea)
// Explicación: Abre archivo, lee línea por línea, parsea con istringstream.
// Ignora líneas inválidas o vacías. Si archivo no existe, retorna mapa vacío.
unordered_map<string, Usuario> cargarUsuarios(const string &nombreArchivo)
{
    unordered_map<string, Usuario> usuarios; // Mapa: cédula -> Usuario
    ifstream archivo(nombreArchivo);         // Abre para lectura
    if (!archivo)
    {
        cout << "Archivo de usuarios no existe. Iniciando con usuarios vacíos." << endl;
        return usuarios;
    }
    string linea;
    while (getline(archivo, linea))
    { // Lee línea por línea
        if (linea.empty())
            continue;             // Salta líneas vacías
        istringstream iss(linea); // Stream para parsear la línea
        string cedula, claveEnc;
        double saldo;
        if (iss >> cedula >> claveEnc >> saldo)
        {                                                        // Extrae los 3 campos
            usuarios[cedula] = Usuario(cedula, claveEnc, saldo); // Agrega al mapa
        }
        else
        {
            cerr << "Línea inválida en archivo de usuarios: " << linea << endl;
        }
    }
    return usuarios;
}

// Guarda usuarios a archivo usuarios.txt (sobrescribe)
// Explicación: Abre para escritura, itera mapa, escribe cada usuario en formato "cedula clave saldo\n".
// Usa fixed y setprecision(2) para saldos con 2 decimales.
void guardarUsuarios(const string &nombreArchivo, const unordered_map<string, Usuario> &usuarios)
{
    ofstream archivo(nombreArchivo); // Abre/sobrescribe
    if (!archivo)
    {
        throw runtime_error("No se pudo guardar usuarios.");
    }
    for (const auto &par : usuarios)
    { // Itera sobre cada par (cédula, Usuario)
        const Usuario &usuario = par.second;
        archivo << usuario.cedula << " "
                << usuario.claveEncriptada << " "
                << fixed << setprecision(2) << usuario.saldo
                << "\n";
    }
}

// Valida acceso de administrador: Encripta la clave ingresada y compara con contenido de sudo.txt
// Explicación: 1. Encripta la clave ingresada con CLAVE_ENCRIPTACION.
// 2. Lee sudo.txt (que debe contener la clave admin encriptada).
// 3. Limpia espacios en la leída y compara.
// Si error en lectura, falla.
bool validarAdministrador(const string &claveIngresada, const string &archivoSudo)
{
    try
    {
        string claveEncriptadaIngresada = encriptarDesencriptar(claveIngresada, CLAVE_ENCRIPTACION);
        string claveEncriptadaArchivo = leerArchivo(archivoSudo);
        // Remover espacios, tabs, newlines de la clave leída con loop simple
        string cleaned;
        for (char ch : claveEncriptadaArchivo)
        {
            if (!isspace(static_cast<unsigned char>(ch)))
            {
                cleaned += ch;
            }
        }
        claveEncriptadaArchivo = cleaned;
        return claveEncriptadaIngresada == claveEncriptadaArchivo;
    }
    catch (const exception &e)
    {
        cerr << "Error al validar administrador: " << e.what() << endl;
        return false;
    }
}

// Registra un nuevo usuario: Encripta la clave y agrega al mapa
// Explicación: Lee cédula, clave, saldo. Valida existencia y saldo >=0.
// Encripta clave, crea Usuario, agrega al mapa.
void registrarUsuario(unordered_map<string, Usuario> &usuarios)
{
    string cedula, clave;
    double saldo;
    cout << "Ingrese cédula: ";
    cin >> cedula;
    if (usuarios.find(cedula) != usuarios.end())
    { // Verifica si ya existe
        cout << "Usuario ya existe." << endl;
        return;
    }
    cout << "Ingrese clave: ";
    cin >> clave;
    cout << "Ingrese saldo inicial (COP): ";
    cin >> saldo;
    if (saldo < 0)
    {
        cout << "Saldo no puede ser negativo." << endl;
        return;
    }

    string claveEnc = encriptarDesencriptar(clave, CLAVE_ENCRIPTACION); // Encripta
    usuarios[cedula] = Usuario(cedula, claveEnc, saldo);                // Agrega
    cout << "Usuario registrado exitosamente." << endl;
}

// Valida acceso de usuario: Compara clave encriptada ingresada con la almacenada
// Explicación: Busca cédula en mapa. Encripta clave ingresada y compara.
bool validarUsuario(const string &cedula, const string &claveIngresada,
                    const unordered_map<string, Usuario> &usuarios)
{
    auto it = usuarios.find(cedula); // Busca en mapa
    if (it == usuarios.end())
    {
        return false; // No encontrado
    }
    string claveEncIngresada = encriptarDesencriptar(claveIngresada, CLAVE_ENCRIPTACION);
    return claveEncIngresada == it->second.claveEncriptada; // Compara encriptadas
}

// Consulta saldo: Cobra 1000 COP por transacción si saldo suficiente
// Explicación: Verifica saldo >= costo. Resta costo, muestra saldo actual.
// Agrega log encriptado de la transacción.
void consultarSaldo(Usuario &usuario, const string &nombreLog, double costoTransaccion = 1000.0)
{
    if (usuario.saldo < costoTransaccion)
    {
        cout << "Saldo insuficiente para costo de transacción (1000 COP)." << endl;
        return;
    }
    double saldoAnterior = usuario.saldo; // Guarda para log
    usuario.saldo -= costoTransaccion;    // Cobra
    cout << "Saldo actual: " << fixed << setprecision(2) << usuario.saldo << " COP" << endl;

    // Log encriptado
    string lineaLog = "CONSULTA: " + usuario.cedula + " - Saldo anterior: " + to_string(saldoAnterior);
    agregarLog(nombreLog, encriptarLog(lineaLog, CLAVE_ENCRIPTACION));
}

// Retira dinero: Cobra cantidad + 1000 COP si saldo suficiente
// Explicación: Lee cantidad, valida >0. Calcula total costo. Si ok, resta y muestra.
// Agrega log encriptado.
void retirarDinero(Usuario &usuario, const string &nombreLog, double costoTransaccion = 1000.0)
{
    double cantidad;
    cout << "Ingrese cantidad a retirar: ";
    cin >> cantidad;
    if (cantidad <= 0)
    {
        cout << "Cantidad inválida." << endl;
        return;
    }
    double totalCosto = cantidad + costoTransaccion;
    if (usuario.saldo < totalCosto)
    {
        cout << "Saldo insuficiente para retiro y costo de transacción." << endl;
        return;
    }
    double saldoAnterior = usuario.saldo;
    usuario.saldo -= totalCosto;
    cout << "Retiro exitoso. Saldo restante: " << fixed << setprecision(2) << usuario.saldo << " COP" << endl;

    // Log encriptado
    string lineaLog = "RETIRO: " + usuario.cedula + " - Cantidad: " + to_string(cantidad) +
                      " - Saldo anterior: " + to_string(saldoAnterior);
    agregarLog(nombreLog, encriptarLog(lineaLog, CLAVE_ENCRIPTACION));
}

// Función principal del sistema de usuarios
int main_user_system()
{
    try
    {
        // Archivos constantes
        const string archivoSudo = "sudo.txt";             // Contiene clave admin encriptada
        const string archivoUsuarios = "usuarios.txt";     // Datos de usuarios
        const string archivoLog = "transacciones_enc.txt"; // Logs encriptados

        // Validación de administrador
        cout << "=== ACCESO ADMINISTRADOR ===" << endl;
        string claveAdminIngresada;
        cout << "Ingrese clave de administrador: ";
        cin >> claveAdminIngresada;

        if (!validarAdministrador(claveAdminIngresada, archivoSudo))
        {
            cout << "Acceso denegado. Clave incorrecta." << endl;
            return 1;
        }
        cout << "Acceso administrador concedido." << endl;

        // Cargar usuarios existentes
        auto usuarios = cargarUsuarios(archivoUsuarios);

        bool salir = false;
        while (!salir)
        { // Loop menú admin
            cout << "\n=== MENÚ ADMINISTRADOR ===" << endl;
            cout << "1. Registrar usuario" << endl;
            cout << "2. Acceder como usuario" << endl;
            cout << "3. Salir" << endl;
            cout << "Seleccione opción: ";
            int opcion;
            cin >> opcion;

            switch (opcion)
            {
            case 1:
            {
                registrarUsuario(usuarios);                 // Registra nuevo
                guardarUsuarios(archivoUsuarios, usuarios); // Guarda cambios
                break;
            }
            case 2:
            {
                // Acceso usuario
                string cedula, claveUsuario;
                cout << "Ingrese cédula: ";
                cin >> cedula;
                cout << "Ingrese clave: ";
                cin >> claveUsuario;

                if (!validarUsuario(cedula, claveUsuario, usuarios))
                {
                    cout << "Usuario o clave incorrecta." << endl;
                    break;
                }

                Usuario &usuario = usuarios[cedula]; // Referencia para modificar
                cout << "Acceso usuario concedido." << endl;

                bool salirUsuario = false;
                while (!salirUsuario)
                { // Loop menú usuario
                    cout << "\n=== MENÚ USUARIO ===" << endl;
                    cout << "1. Consultar saldo (costo: 1000 COP)" << endl;
                    cout << "2. Retirar dinero (costo: 1000 COP + cantidad)" << endl;
                    cout << "3. Salir" << endl;
                    cout << "Seleccione opción: ";
                    int opUsuario;
                    cin >> opUsuario;

                    switch (opUsuario)
                    {
                    case 1:
                        consultarSaldo(usuario, archivoLog); // Consulta con costo
                        break;
                    case 2:
                        retirarDinero(usuario, archivoLog); // Retiro con costo
                        break;
                    case 3:
                        salirUsuario = true;
                        break;
                    default:
                        cout << "Opción inválida." << endl;
                    }
                }
                // Guarda después de sesión usuario
                guardarUsuarios(archivoUsuarios, usuarios);
                break;
            }
            case 3:
                salir = true;
                break;
            default:
                cout << "Opción inválida." << endl;
            }
        }

        cout << "Saliendo del sistema." << endl;
    }
    catch (const exception &e)
    {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}

// Función principal para el sistema de usuarios
int main()
{
    return main_user_system();
}