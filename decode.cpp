#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include "bit_utils.h"

using namespace std;

// Decodificación método 1: Inversión inversa simple
vector<bool> decodeMethod1(const vector<bool> &bits, int n)
{
    if (n <= 0)
    {
        throw invalid_argument("n debe ser positivo");
    }
    vector<bool> decoded = bits;
    int totalBlocks = (bits.size() + n - 1) / n;

    for (int block = 0; block < totalBlocks; block++)
    {
        int start = block * n;
        int end = min(start + n, (int)bits.size());
        vector<bool> current;
        for (int i = start; i < end; i++)
        {
            current.push_back(bits[i]);
        }

        if (block == 0)
        {
            // Primer bloque: invertir todos
            for (int i = 0; i < current.size(); i++)
            {
                current[i] = !current[i];
            }
        }
        else
        {
            // Bloque anterior decodificado
            int prevStart = (block - 1) * n;
            int prevEnd = min(prevStart + n, (int)bits.size());
            vector<bool> prev;
            for (int i = prevStart; i < prevEnd; i++)
            {
                prev.push_back(decoded[i]);
            }
            pair<int, int> counts = countBits(prev);
            int ones = counts.first;
            int zeros = counts.second;

            if (ones == zeros)
            {
                // Invertir todos
                for (int i = 0; i < current.size(); i++)
                {
                    current[i] = !current[i];
                }
            }
            else if (zeros > ones)
            {
                // Invertir cada 2
                for (int i = 0; i + 1 < current.size(); i += 2)
                {
                    current[i] = !current[i];
                    current[i + 1] = !current[i + 1];
                }
            }
            else
            {
                // Invertir cada 3
                for (int i = 0; i + 2 < current.size(); i += 3)
                {
                    current[i] = !current[i];
                    current[i + 1] = !current[i + 1];
                    current[i + 2] = !current[i + 2];
                }
            }
        }

        // Copiar de vuelta
        for (int i = 0; i < current.size(); i++)
        {
            decoded[start + i] = current[i];
        }
    }
    return decoded;
}

// Decodificación método 2: Rotación a la izquierda
vector<bool> decodeMethod2(const vector<bool> &bits, int n)
{
    if (n <= 0)
    {
        throw invalid_argument("n debe ser positivo");
    }
    vector<bool> decoded = bits;
    int totalBlocks = (bits.size() + n - 1) / n;

    for (int block = 0; block < totalBlocks; block++)
    {
        int start = block * n;
        int end = min(start + n, (int)bits.size());
        vector<bool> current;
        for (int i = start; i < end; i++)
        {
            current.push_back(bits[i]);
        }

        if (current.size() > 1)
        {
            bool first = current[0];
            for (int i = 0; i < current.size() - 1; i++)
            {
                current[i] = current[i + 1];
            }
            current.back() = first;
        }

        for (int i = 0; i < current.size(); i++)
        {
            decoded[start + i] = current[i];
        }
    }
    return decoded;
}

// Leer archivo binario a bits
vector<bool> readBitsFromFile(const string &filename)
{
    ifstream file(filename, ios::binary);
    if (!file)
    {
        throw runtime_error("No se pudo abrir entrada: " + filename);
    }
    vector<bool> bits;
    char c;
    while (file.get(c))
    {
        vector<bool> charBits = charToBits(c);
        for (bool b : charBits)
        {
            bits.push_back(b);
        }
    }
    return bits;
}

// Escribir bits a archivo texto
void writeBitsToTextFile(const string &filename, const vector<bool> &bits)
{
    ofstream file(filename, ios::binary);
    if (!file)
    {
        throw runtime_error("No se pudo abrir salida: " + filename);
    }
    int totalBytes = (bits.size() + 7) / 8;
    for (int i = 0; i < totalBytes; i++)
    {
        char c = 0;
        for (int j = 0; j < 8; j++)
        {
            int pos = i * 8 + j;
            c = c << 1;
            if (pos < bits.size() && bits[pos])
            {
                c = c | 1;
            }
        }
        file.put(c);
    }
}

// Función principal para decodificación
int main()
{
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

    if (n <= 0 || (method != 1 && method != 2))
    {
        cout << "Entrada inválida." << endl;
        return 1;
    }

    try
    {
        vector<bool> bits = readBitsFromFile(input);
        vector<bool> decoded;

        if (method == 1)
        {
            decoded = decodeMethod1(bits, n);
        }
        else
        {
            decoded = decodeMethod2(bits, n);
        }

        writeBitsToTextFile(output, decoded);
        cout << "Decodificado en " << output << endl;
    }
    catch (const exception &e)
    {
        cout << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}