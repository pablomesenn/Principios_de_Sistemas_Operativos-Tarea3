#include "../include/functions.h"

int first_fit(int tamano) {
    for (int i = 0; i < total_bloques; i++) {
        // si el bloque está libre y tiene suficiente espacio
        if (bloques[i].libre && bloques[i].tamano >= tamano) {
            return i; // devuelve el índice del bloque
        }
    }
    return -1; // no hay bloque disponible
}

int best_fit(int tamano) {
    int mejor = -1;                   // índice del mejor bloque encontrado
    int menor_diff = MEM_SIZE + 1;    // diferencia mínima inicial (grande)

    for (int i = 0; i < total_bloques; i++) {
        if (bloques[i].libre && bloques[i].tamano >= tamano) {
            int diff = bloques[i].tamano - tamano;
            // se actualiza si el bloque se ajusta mejor
            if (diff < menor_diff) {
                menor_diff = diff;
                mejor = i;
            }
        }
    }
    return mejor; // devuelve el bloque que más se ajusta
}

int worst_fit(int tamano) {
    int peor = -1;   // índice del peor (más grande) bloque
    int mayor = -1;  // tamaño del bloque más grande

    for (int i = 0; i < total_bloques; i++) {
        if (bloques[i].libre && bloques[i].tamano >= tamano) {
            if (bloques[i].tamano > mayor) {
                mayor = bloques[i].tamano;
                peor = i;
            }
        }
    }
    return peor; // devuelve el índice del bloque más grande
}
