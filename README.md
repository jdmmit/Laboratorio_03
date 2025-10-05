# Práctica 3 - Informática II: Codificación de Archivos y Sistema de Cajero Electrónico

## Introducción
Esta práctica implementa los ejercicios descritos en el documento `inforII-u4-practica-3.pdf` de la Universidad de Antioquia. El proyecto está desarrollado en C++ y se divide en dos partes principales:

1. **Codificación y Decodificación de Archivos**: Programas para codificar archivos de texto a binario usando dos métodos basados en manipulación de bits, y decodificarlos de vuelta a texto.
2. **Sistema de Cajero Electrónico**: Un sistema de gestión de usuarios con acceso administrador, registro de usuarios, consulta de saldo y retiros, con costos por transacción y encriptación de datos sensibles.

El código sigue las indicaciones del PDF:
- Uso de manipulación de bits (usando `std::vector<bool>` para eficiencia).
- Manejo de archivos en modo binario y texto.
- Gestión de excepciones con `try-catch`.
- Encriptación simple (XOR) para claves y logs de transacciones.
- Cumplimiento de reglas de codificación (métodos 1 y 2) y sistema de usuarios con costos (1000 COP por acceso/retiro).

**Nota para principiantes**: Cada archivo de código incluye comentarios detallados paso a paso explicando qué hace cada función y línea. Lee los comentarios en el código para aprender conceptos como bits, archivos, mapas y encriptación básica.

## Estructura del Proyecto
- `bit_utils.h`: Header con funciones auxiliares para manipular bits (compartido entre encode y decode).
- `encode.cpp`: Programa para codificar un archivo de texto a binario.
- `decode.cpp`: Programa para decodificar un archivo binario a texto.
- `user_system.cpp`: Sistema completo de cajero electrónico con encriptación.
- `Practica3_InformaticaII.pro`: Archivo de proyecto para Qt Creator.
- `inforII-u4-practica-3.pdf`: Documento de la práctica (referencia).
- `README.md`: Este archivo.


### 1. Setup Inicial (para Sistema de Usuarios)

1. La clave admin original es cualquier string, pero para ejemplo, usa "admin123".
2. Encripta: La función XOR usa `CLAVE_ENCRIPTACION = "claveadmin123"`.
3. Para generar `sudo.txt` manualmente o vía código simple (ver ejemplo abajo).

Ejemplo para generar `sudo.txt` (ejecuta este snippet en un main temporal o usa online XOR tool):
```cpp
#include <iostream>
#include <string>
#include "user_system.cpp"  // Incluye la función (o copia)

int main() {
    std::string claveAdmin = "admin123";  // Tu clave admin
    std::string encriptada = encriptarDesencriptar(claveAdmin, CLAVE_ENCRIPTACION);
    std::cout << encriptada << std::endl;  // Copia esta salida a sudo.txt
    return 0;
}
```

## Cómo usar el proyecto en Qt Creator

1. Abre Qt Creator
2. Abre el proyecto seleccionando el archivo `Practica3_InformaticaII.pro`
3. El proyecto está configurado con tres targets (objetivos de compilación):
   - `encode`: Para codificar archivos de texto a binario
   - `decode`: Para decodificar archivos binarios a texto
   - `user_system`: Para ejecutar el sistema de cajero electrónico

4. Para ejecutar cada componente:
   - Selecciona el target correspondiente en la barra de herramientas
   - Haz clic en el botón de ejecutar (triángulo verde) o presiona Ctrl+R

5. Cada componente se puede ejecutar independientemente:
   - `encode`: Codifica archivos usando uno de los dos métodos
   - `decode`: Decodifica archivos previamente codificados
   - `user_system`: Sistema de cajero con acceso de administrador y usuarios

## Explicación del Código para Principiantes

### Parte 1: Codificación y Decodificación de Archivos

#### ¿Qué es la codificación?
La codificación es como convertir un mensaje legible por humanos en un formato diferente. En este caso, convertimos texto normal en datos binarios (ceros y unos) usando reglas especiales.

#### ¿Qué son los bits?
Los bits son los bloques más pequeños de información en una computadora. Solo pueden ser 0 o 1. Un byte (8 bits) puede representar un carácter como 'A', 'B', '1', etc.

#### ¿Cómo funciona la codificación en este proyecto?

**Método 1 - Reglas especiales:**
1. Dividimos el texto en bloques del tamaño especificado por el usuario (semilla n)
2. Para el primer bloque: invertimos todos los bits (0 se convierte en 1, y 1 en 0)
3. Para los bloques siguientes: contamos cuántos 1s y 0s hay en el bloque anterior sin codificar:
   - Si hay igual cantidad de 1s y 0s: invertimos todos los bits
   - Si hay más 0s que 1s: invertimos cada 2 bits consecutivos
   - Si hay más 1s que 0s: invertimos cada 3 bits consecutivos

**Método 2 - Rotación simple:**
1. Dividimos el texto en bloques del tamaño especificado
2. Para cada bloque: movemos el último bit al principio (rotación a la derecha)

#### ¿Cómo funciona la decodificación?
La decodificación es el proceso inverso. Toma los datos codificados y los convierte de vuelta al texto original usando las mismas reglas pero en orden inverso.

#### Archivos importantes:
- `bit_utils.h`: Contiene funciones útiles para trabajar con bits (convertir carácter a bits, contar 1s y 0s, etc.)
- `encode.cpp`: Programa principal para codificar archivos de texto a binario
- `decode.cpp`: Programa principal para decodificar archivos binarios a texto

### Parte 2: Sistema de Cajero Electrónico

#### ¿Qué hace este sistema?
Es como un cajero automático básico que permite:
1. Acceso de administrador para gestionar usuarios
2. Registro de nuevos usuarios
3. Acceso de usuarios registrados
4. Consulta de saldo (con costo de 1000 COP)
5. Retiro de dinero (con costo de 1000 COP + monto retirado)
6. Registro de transacciones en archivos encriptados

#### ¿Qué es la encriptación?
La encriptación es como poner un mensaje en una caja con candado para que nadie más pueda leerlo. En este caso, usamos una técnica simple llamada XOR.

#### ¿Qué es XOR?
XOR es una operación lógica que funciona así:
- 0 XOR 0 = 0
- 0 XOR 1 = 1
- 1 XOR 0 = 1
- 1 XOR 1 = 0

La ventaja de XOR es que si aplicas la misma operación dos veces, recuperas el valor original. Es decir, encriptar y desencriptar usan la misma función.

#### ¿Cómo funciona el sistema?
1. **Inicio**: El administrador debe ingresar una clave para acceder
2. **Menú de administrador**: Puede registrar nuevos usuarios o acceder como usuario
3. **Registro de usuarios**: Se guarda la cédula, clave (encriptada) y saldo inicial
4. **Acceso de usuario**: Debe ingresar cédula y clave para acceder
5. **Operaciones bancarias**: Consultar saldo o retirar dinero (ambas cobran una comisión)
6. **Seguridad**: Todas las claves y transacciones se guardan encriptadas

#### Archivos importantes:
- `user_system.cpp`: Contiene todo el código del sistema de cajero
- `usuarios.txt`: Guarda la información de los usuarios (cédula, clave encriptada, saldo)
- `sudo.txt`: Guarda la clave del administrador encriptada
- `transacciones_enc.txt`: Guarda el registro de transacciones encriptado

#### Conceptos importantes de programación aprendidos:
1. **Manejo de archivos**: Leer y escribir datos en archivos de texto y binarios
2. **Estructuras de datos**: Usar `unordered_map` para guardar usuarios (como un diccionario)
3. **Clases y objetos**: La clase `Usuario` representa a un usuario del sistema
4. **Excepciones**: Manejo de errores con `try-catch`
5. **Funciones**: Bloques de código reutilizables
6. **Encriptación básica**: Proteger información sensible