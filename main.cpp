#include <iostream>
#include <fstream>
#include <vector>
#include <stdexcept>
#include "bit_utils.h"

using namespace std;

// Codificación método 1
vector<bool> encodeMethod1(const vector<bool>& bits, int n) {
    if (n <= 0) {
        throw invalid_argument("n debe ser positivo");
    }
    vector<bool> encoded = bits;
    int totalBlocks = (bits.size() + n - 1) / n;

    for (int block = 0; block < totalBlocks; block++) {
        int start = block * n;
        int end = min(start + n, (int)bits.size());
        vector<bool> current;
        for (int i = start; i < end; i++) {
            current.push_back(bits[i]);
        }

        if (block == 0) {
            // Primer bloque: invertir todos
            for (int i = 0; i < current.size(); i++) {
                current[i] = !current[i];
            }
        } else {
            // Bloque anterior original
            int prevStart = (block - 1) * n;
            int prevEnd = min(prevStart + n, (int)bits.size());
            vector<bool> prev;
            for (int i = prevStart; i < prevEnd; i++) {
                prev.push_back(bits[i]);
            }
            pair<int, int> counts = countBits(prev);
            int ones = counts.first;
            int zeros = counts.second;

            if (ones == zeros) {
                // Invertir todos
                for (int i = 0; i < current.size(); i++) {
                    current[i] = !current[i];
                }
            } else if (zeros > ones) {
                // Invertir cada 2
                for (int i = 0; i + 1 < current.size(); i += 2) {
                    current[i] = !current[i];
                    current[i + 1] = !current[i + 1];
                }
            } else {
                // Invertir cada 3
                for (int i = 0; i + 2 < current.size(); i += 3) {
                    current[i] = !current[i];
                    current[i + 1] = !current[i + 1];
                    current[i + 2] = !current[i + 2];
                }
            }
        }

        // Copiar de vuelta
        for (int i = 0; i < current.size(); i++) {
            encoded[start + i] = current[i];
        }
    }
    return encoded;
}

// Codificación método 2: Rotación simple a la derecha
vector<bool> encodeMethod2(const vector<bool>& bits, int n) {
    if (n <= 0) {
        throw invalid_argument("n debe ser positivo");
    }
    vector<bool> encoded = bits;
    int totalBlocks = (bits.size() + n - 1) / n;

    for (int block = 0; block < totalBlocks; block++) {
        int start = block * n;
        int end = min(start + n, (int)bits.size());
        vector<bool> current;
        for (int i = start; i < end; i++) {
            current.push_back(bits[i]);
        }

        if (current.size() > 0) {
            bool last = current.back();
            for (int i = current.size() - 1; i > 0; i--) {
                current[i] = current[i - 1];
            }
            current[0] = last;
        }

        for (int i = 0; i < current.size(); i++) {
            encoded[start + i] = current[i];
        }
    }
    return encoded;
}

// Leer archivo a bits
vector<bool> readFileToBits(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file) {
        throw runtime_error("No se pudo abrir entrada: " + filename);
    }
    vector<bool> bits;
    char c;
    while (file.get(c)) {
        vector<bool> charBits = charToBits(c);
        for (bool b : charBits) {
            bits.push_back(b);
        }
    }
    return bits;
}

// Escribir bits a archivo binario
void writeBitsToFile(const string& filename, const vector<bool>& bits) {
    ofstream file(filename, ios::binary);
    if (!file) {
        throw runtime_error("No se pudo abrir salida: " + filename);
    }
    int totalBytes = (bits.size() + 7) / 8;
    for (int i = 0; i < totalBytes; i++) {
        char c = 0;
        for (int j = 0; j < 8; j++) {
            int pos = i * 8 + j;
            c = c << 1;
            if (pos < bits.size() && bits[pos]) {
                c = c | 1;
            }
        }
        file.put(c);
    }
}

// Decodificación método 1: Inversión inversa simple
vector<bool> decodeMethod1(const vector<bool>& bits, int n) {
    if (n <= 0) {
        throw invalid_argument("n debe ser positivo");
    }
    vector<bool> decoded = bits;
    int totalBlocks = (bits.size() + n - 1) / n;

    for (int block = 0; block < totalBlocks; block++) {
        int start = block * n;
        int end = min(start + n, (int)bits.size());
        vector<bool> current;
        for (int i = start; i < end; i++) {
            current.push_back(bits[i]);
        }

        if (block == 0) {
            // Primer bloque: invertir todos
            for (int i = 0; i < current.size(); i++) {
                current[i] = !current[i];
            }
        } else {
            // Bloque anterior decodificado
            int prevStart = (block - 1) * n;
            int prevEnd = min(prevStart + n, (int)bits.size());
            vector<bool> prev;
            for (int i = prevStart; i < prevEnd; i++) {
                prev.push_back(decoded[i]);
            }
            pair<int, int> counts = countBits(prev);
            int ones = counts.first;
            int zeros = counts.second;

            if (ones == zeros) {
                // Invertir todos
                for (int i = 0; i < current.size(); i++) {
                    current[i] = !current[i];
                }
            } else if (zeros > ones) {
                // Invertir cada 2
                for (int i = 0; i + 1 < current.size(); i += 2) {
                    current[i] = !current[i];
                    current[i + 1] = !current[i + 1];
                }
            } else {
                // Invertir cada 3
                for (int i = 0; i + 2 < current.size(); i += 3) {
                    current[i] = !current[i];
                    current[i + 1] = !current[i + 1];
                    current[i + 2] = !current[i + 2];
                }
            }
        }

        // Copiar de vuelta
        for (int i = 0; i < current.size(); i++) {
            decoded[start + i] = current[i];
        }
    }
    return decoded;
}

// Decodificación método 2: Rotación a la izquierda
vector<bool> decodeMethod2(const vector<bool>& bits, int n) {
    if (n <= 0) {
        throw invalid_argument("n debe ser positivo");
    }
    vector<bool> decoded = bits;
    int totalBlocks = (bits.size() + n - 1) / n;

    for (int block = 0; block < totalBlocks; block++) {
        int start = block * n;
        int end = min(start + n, (int)bits.size());
        vector<bool> current;
        for (int i = start; i < end; i++) {
            current.push_back(bits[i]);
        }

        if (current.size() > 1) {
            bool first = current[0];
            for (int i = 0; i < current.size() - 1; i++) {
                current[i] = current[i + 1];
            }
            current.back() = first;
        }

        for (int i = 0; i < current.size(); i++) {
            decoded[start + i] = current[i];
        }
    }
    return decoded;
}

// Leer archivo binario a bits
vector<bool> readBitsFromFile(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file) {
        throw runtime_error("No se pudo abrir entrada: " + filename);
    }
    vector<bool> bits;
    char c;
    while (file.get(c)) {
        vector<bool> charBits = charToBits(c);
        for (bool b : charBits) {
            bits.push_back(b);
        }
    }
    return bits;
}

// Escribir bits a archivo texto
void writeBitsToTextFile(const string& filename, const vector<bool>& bits) {
    ofstream file(filename, ios::binary);
    if (!file) {
        throw runtime_error("No se pudo abrir salida: " + filename);
    }
    int totalBytes = (bits.size() + 7) / 8;
    for (int i = 0; i < totalBytes; i++) {
        char c = 0;
        for (int j = 0; j < 8; j++) {
            int pos = i * 8 + j;
            c = c << 1;
            if (pos < bits.size() && bits[pos]) {
                c = c | 1;
            }
        }
        file.put(c);
    }
}

// Función para ejecutar la codificación
void runEncode() {
    string input, output;
    int n, method;

    cout << "=== CODIFICACIÓN DE ARCHIVOS ===" << endl;
    cout << "Archivo texto entrada: ";
    getline(cin >> ws, input);
    cout << "Archivo binario salida: ";
    getline(cin >> ws, output);
    cout << "Semilla n: ";
    cin >> n;
    cout << "Método (1 o 2): ";
    cin >> method;

    if (n <= 0 || (method != 1 && method != 2)) {
        cout << "Entrada inválida." << endl;
        return;
    }

    try {
        vector<bool> bits = readFileToBits(input);
        vector<bool> encoded;

        if (method == 1) {
            encoded = encodeMethod1(bits, n);
        } else {
            encoded = encodeMethod2(bits, n);
        }

        writeBitsToFile(output, encoded);
        cout << "Codificado en " << output << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// Función para ejecutar la decodificación
void runDecode() {
    string input, output;
    int n, method;

    cout << "=== DECODIFICACIÓN DE ARCHIVOS ===" << endl;
    cout << "Archivo binario entrada: ";
    getline(cin >> ws, input);
    cout << "Archivo texto salida: ";
    getline(cin >> ws, output);
    cout << "Semilla n: ";
    cin >> n;
    cout << "Método (1 o 2): ";
    cin >> method;

    if (n <= 0 || (method != 1 && method != 2)) {
        cout << "Entrada inválida." << endl;
        return;
    }

    try {
        vector<bool> bits = readBitsFromFile(input);
        vector<bool> decoded;

        if (method == 1) {
            decoded = decodeMethod1(bits, n);
        } else {
            decoded = decodeMethod2(bits, n);
        }

        writeBitsToTextFile(output, decoded);
        cout << "Decodificado en " << output << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// Función para ejecutar el sistema de usuarios
void runUserSystem();

int main() {
    int opcion;
    
    cout << "=== PRÁCTICA 3 - INFORMÁTICA II ===" << endl;
    cout << "Seleccione una opción:" << endl;
    cout << "1. Codificar archivo" << endl;
    cout << "2. Decodificar archivo" << endl;
    cout << "3. Sistema de cajero electrónico" << endl;
    cout << "4. Salir" << endl;
    cout << "Opción: ";
    cin >> opcion;
    
    switch(opcion) {
        case 1:
            runEncode();
            break;
        case 2:
            runDecode();
            break;
        case 3:
            runUserSystem();
            break;
        case 4:
            cout << "Saliendo..." << endl;
            break;
        default:
            cout << "Opción inválida." << endl;
            break;
    }
    
    return 0;
}

// Incluimos el sistema de usuarios al final para evitar conflictos de declaración
// Esto permite que main() conozca la función runUserSystem() antes de su definición
void runUserSystem() {
    // Ejecutar el sistema de usuarios desde otro archivo
    // Esto es solo una declaración anticipada; la implementación está en user_system.cpp
    // Para este ejemplo simplificado, simulamos una llamada al sistema
    
    cout << "Iniciando sistema de cajero electrónico..." << endl;
    cout << "Por favor, compile y ejecute user_system.cpp por separado." << endl;
    cout << "Este programa demuestra cómo integrar todos los componentes." << endl;
}