#ifndef SUDO_GENERATOR_H
#define SUDO_GENERATOR_H

#include <iostream>
#include <string>
#include "bit_utils.h"

// Clave de encriptación utilizada en el sistema
const std::string CLAVE_ENCRIPTACION = "claveadmin123";

// Función para generar el contenido de sudo.txt
// Esta función encripta una clave de administrador usando XOR
// El resultado debe ser guardado en el archivo sudo.txt
std::string generarSudoContenido(const std::string& claveAdmin) {
    std::string encriptada = encriptarDesencriptar(claveAdmin, CLAVE_ENCRIPTACION);
    return encriptada;
}

// Función de ayuda para mostrar cómo generar sudo.txt
void mostrarInstruccionesSudo() {
    std::cout << "=== Instrucciones para generar sudo.txt ===" << std::endl;
    std::cout << "1. Ejecute este programa" << std::endl;
    std::cout << "2. Ingrese la clave de administrador que desea usar" << std::endl;
    std::cout << "3. Copie la salida generada" << std::endl;
    std::cout << "4. Cree un archivo llamado 'sudo.txt'" << std::endl;
    std::cout << "5. Pegue la salida en ese archivo" << std::endl;
    std::cout << "6. Guarde el archivo en el mismo directorio que user_system" << std::endl;
}

#endif // SUDO_GENERATOR_H