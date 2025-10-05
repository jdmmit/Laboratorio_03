#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include "bit_utils.h"

using namespace std;

// Codificación método 1: Inversión de bits según reglas simples
vector<bool> encodeMethod1(const vector<bool> &bits, int n)
{
    if (n <= 0)
    {
        throw invalid_argument("n debe ser positivo");
    }
    vector<bool> encoded = bits;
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
            // Bloque anterior original
            int prevStart = (block - 1) * n;
            int prevEnd = min(prevStart + n, (int)bits.size());
            vector<bool> prev;
            for (int i = prevStart; i < prevEnd; i++)
            {
                prev.push_back(bits[i]);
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
            encoded[start + i] = current[i];
        }
    }
    return encoded;
}

// Codificación método 2: Rotación simple a la derecha
vector<bool> encodeMethod2(const vector<bool> &bits, int n)
{
    if (n <= 0)
    {
        throw invalid_argument("n debe ser positivo");
    }
    vector<bool> encoded = bits;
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

        if (current.size() > 0)
        {
            bool last = current.back();
            for (int i = current.size() - 1; i > 0; i--)
            {
                current[i] = current[i - 1];
            }
            current[0] = last;
        }

        for (int i = 0; i < current.size(); i++)
        {
            encoded[start + i] = current[i];
        }
    }
    return encoded;
}

// Leer archivo a bits
vector<bool> readFileToBits(const string &filename)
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

// Escribir bits a archivo binario
void writeBitsToFile(const string &filename, const vector<bool> &bits)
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

// Función principal para codificación
int main()
{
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

    if (n <= 0 || (method != 1 && method != 2))
    {
        cout << "Entrada inválida." << endl;
        return 1;
    }

    try
    {
        vector<bool> bits = readFileToBits(input);
        vector<bool> encoded;

        if (method == 1)
        {
            encoded = encodeMethod1(bits, n);
        }
        else
        {
            encoded = encodeMethod2(bits, n);
        }

        writeBitsToFile(output, encoded);
        cout << "Codificado en " << output << endl;
    }
    catch (const exception &e)
    {
        cout << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}