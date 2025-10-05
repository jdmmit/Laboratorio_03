#include <iostream>
#include <string>
#include "sudo_generator.h"

int main() {
    mostrarInstruccionesSudo();
    
    std::string claveAdmin;
    std::cout << "\nIngrese la clave de administrador que desea usar: ";
    std::getline(std::cin, claveAdmin);
    
    std::string contenidoEncriptado = generarSudoContenido(claveAdmin);
    
    std::cout << "\nContenido para sudo.txt:" << std::endl;
    std::cout << contenidoEncriptado << std::endl;
    
    std::cout << "\nGuarde este contenido en un archivo llamado 'sudo.txt'" << std::endl;
    
    return 0;
}