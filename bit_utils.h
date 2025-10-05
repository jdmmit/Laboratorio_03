#ifndef BIT_UTILS_H
#define BIT_UTILS_H

#include <vector>
#include <utility> // Para std::pair

// Convierte un caracter a su representación binaria (8 bits, MSB primero)
// Explicación: Toma un char (8 bits) y lo descompone en un vector de bools,
// donde cada bool representa un bit. Empezamos desde el bit más significativo (MSB).
std::vector<bool> charToBits(char c)
{
    std::vector<bool> bits(8);
    for (int i = 7; i >= 0; --i)
    {
        bits[i] = (c & 1); // Extrae el bit menos significativo
        c >>= 1;           // Desplaza a la derecha para el siguiente bit
    }
    return bits;
}

// Convierte un vector de bits a un caracter (8 bits, MSB primero)
// Explicación: Reconstruye un char a partir de los bits, empezando por el MSB.
// Cada bit se desplaza a la izquierda y se OR con el resultado.
char bitsToChar(const std::vector<bool> &bits)
{
    char c = 0;
    for (size_t i = 0; i < bits.size(); ++i)
    {
        c <<= 1;              // Desplaza a la izquierda
        c |= bits[i] ? 1 : 0; // Agrega el bit actual
    }
    return c;
}

// Invierte todos los bits en un bloque (NOT lógico a cada bit)
// Explicación: Para cada bit en el vector, cambia 0 por 1 y 1 por 0.
// Útil para el primer bloque o cuando hay igual número de 1s y 0s.
// Nota: Para vector<bool>, usamos índices para modificación segura.
void invertBits(std::vector<bool> &block)
{
    for (size_t i = 0; i < block.size(); ++i)
    {
        block[i] = !block[i]; // Invierte usando índice
    }
}

// Invierte cada 2 bits consecutivos en un bloque
// Explicación: Recorre el bloque de 2 en 2 bits e invierte cada par.
// Si el bloque no es múltiplo de 2, el último bit (si existe) no se toca.
// Se usa cuando hay más 0s que 1s en el bloque anterior.
// Nota: Usamos índices para vector<bool>.
void invertEvery2Bits(std::vector<bool> &block)
{
    for (size_t i = 0; i + 1 < block.size(); i += 2)
    {
        block[i] = !block[i];         // Invierte primer bit del par
        block[i + 1] = !block[i + 1]; // Invierte segundo bit del par
    }
}

// Invierte cada 3 bits consecutivos en un bloque
// Explicación: Similar a invertEvery2Bits, pero de 3 en 3.
// Se usa cuando hay más 1s que 0s en el bloque anterior.
// Bits restantes al final no se modifican.
// Nota: Usamos índices.
void invertEvery3Bits(std::vector<bool> &block)
{
    for (size_t i = 0; i + 2 < block.size(); i += 3)
    {
        block[i] = !block[i];         // Primer bit
        block[i + 1] = !block[i + 1]; // Segundo bit
        block[i + 2] = !block[i + 2]; // Tercer bit
    }
}

// Cuenta la cantidad de 1s y 0s en un bloque de bits
// Explicación: Itera sobre el vector y cuenta cuántos true (1) y false (0).
// Retorna un par {número de 1s, número de 0s} para decidir la regla de codificación.
std::pair<int, int> countBits(const std::vector<bool> &block)
{
    int ones = 0, zeros = 0;
    for (bool bit : block)
    {
        if (bit)
            ++ones; // Si true, incrementa 1s
        else
            ++zeros; // Si false, incrementa 0s
    }
    return {ones, zeros};
}

#endif // BIT_UTILS_H