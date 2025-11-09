#include <stdio.h>
#include <stdlib.h>
#include "../include/functions.h"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Uso: %s <ruta/archivo.txt> <modo>\n", argv[0]);
        printf("Modos: 1=FirstFit  2=BestFit  3=WorstFit\n");
        return 1;
    }

    const char *archivo = argv[1];
    int modo = atoi(argv[2]);

    inicializar_memoria();
    leer_archivo(archivo, modo);

    reporte_fugas();

    // al final liberar el bloque grande
    free(memoria);
    return 0;
}
