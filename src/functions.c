#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/functions.h"

char *memoria = NULL;
Bloque bloques[MAX_VARS];
Variable variables[MAX_VARS];
int total_bloques = 0;
int total_vars = 0;

void inicializar_memoria(void) {
    memoria = (char*)malloc(MEM_SIZE);
    if (memoria == NULL) {
        printf("Error al reservar memoria inicial.\n");
        exit(1);
    }

    // bloque único libre
    bloques[0].inicio = 0;
    bloques[0].tamano = MEM_SIZE;
    bloques[0].libre = 1;
    total_bloques = 1;
    total_vars = 0;
}

void imprimir_estado(void) {
    printf("\n--- ESTADO DE LA MEMORIA ---\n");
    for (int i = 0; i < total_bloques; i++) {
        printf("Bloque %d: inicio=%d, tam=%d, %s\n",
               i,
               bloques[i].inicio,
               bloques[i].tamano,
               bloques[i].libre ? "LIBRE" : "OCUPADO");
    }
    printf("----------------------------\n\n");
}

// obtiene índice del algoritmo según modo
static int obtener_bloque_libre(int tamano, int modo) {
    switch (modo) {
        case 1: return first_fit(tamano);
        case 2: return best_fit(tamano);
        case 3: return worst_fit(tamano);
        default: return first_fit(tamano);
    }
}

void alloc_mem(char *nombre, int tamano, int modo) {
    int idx = obtener_bloque_libre(tamano, modo);
    if (idx == -1) {
        printf("ALLOC: no hay espacio para %s (%d bytes)\n", nombre, tamano);
        return;
    }

    // guardar info original del bloque
    int inicio_original = bloques[idx].inicio;
    int tamano_original = bloques[idx].tamano;

    // ocupar el bloque con el tamaño solicitado
    bloques[idx].libre = 0;
    bloques[idx].tamano = tamano;

    // si sobra espacio, crear un bloque libre después
    int sobrante = tamano_original - tamano;
    if (sobrante > 0) {
        // mover bloques hacia la derecha
        for (int i = total_bloques; i > idx + 1; i--) {
            bloques[i] = bloques[i - 1];
        }
        bloques[idx + 1].inicio = inicio_original + tamano;
        bloques[idx + 1].tamano = sobrante;
        bloques[idx + 1].libre = 1;
        total_bloques++;
    }

    // registrar variable
    strcpy(variables[total_vars].nombre, nombre);
    variables[total_vars].inicio = inicio_original;
    variables[total_vars].tamano = tamano;
    total_vars++;

    // rellenar con la letra de la variable
    memset(memoria + inicio_original, nombre[0], tamano);

    printf("ALLOC %s (%d) en %d\n", nombre, tamano, inicio_original);
}

void free_mem(char *nombre) {
    // buscar variable
    int vindex = -1;
    for (int i = 0; i < total_vars; i++) {
        if (strcmp(variables[i].nombre, nombre) == 0) {
            vindex = i;
            break;
        }
    }
    if (vindex == -1) {
        printf("FREE: variable %s no encontrada\n", nombre);
        return;
    }

    int inicio = variables[vindex].inicio;

    // marcar bloque como libre
    for (int j = 0; j < total_bloques; j++) {
        if (bloques[j].inicio == inicio) {
            bloques[j].libre = 1;
            break;
        }
    }

    // borrar variable
    borrar_variable(nombre);

    printf("FREE %s\n", nombre);
}

void realloc_mem(char *nombre, int nuevo_tamano, int modo) {
    // liberar y volver a asignar
    printf("REALLOC %s -> %d\n", nombre, nuevo_tamano);
    free_mem(nombre);
    alloc_mem(nombre, nuevo_tamano, modo);
}

void leer_archivo(const char *archivo, int modo) {
    FILE *fp = fopen(archivo, "r");
    if (!fp) {
        printf("No se pudo abrir %s\n", archivo);
        exit(1);
    }

    char linea[128];
    while (fgets(linea, sizeof(linea), fp)) {
        if (linea[0] == '#' || linea[0] == '\n') continue;

        char cmd[20], var[20];
        int size;

        if (sscanf(linea, "ALLOC %s %d", var, &size) == 2) {
            alloc_mem(var, size, modo);
        } else if (sscanf(linea, "REALLOC %s %d", var, &size) == 2) {
            realloc_mem(var, size, modo);
        } else if (sscanf(linea, "FREE %s", var) == 1) {
            free_mem(var);
        } else if (strncmp(linea, "PRINT", 5) == 0) {
            imprimir_estado();
        }
    }

    fclose(fp);
}

void reporte_fugas(void) {
    int fugas = 0;
    printf("\n[Resumen de posibles fugas de memoria]\n\n");

    for (int i = 0; i < total_vars; i++) {
        int inicio = variables[i].inicio;
        int encontrado = 0;

        // buscar el bloque que corresponde a esa variable
        for (int j = 0; j < total_bloques; j++) {
            if (bloques[j].inicio == inicio) {
                encontrado = 1;
                // solo reportar si el bloque sigue ocupado
                if (!bloques[j].libre) {
                    printf(" - Variable %d %s: %d bytes sin liberar (inicio %d)\n",
                           bloques[j].libre,
                           variables[i].nombre,
                           variables[i].tamano,
                           inicio);
                    fugas++;
                }
                break;
            }
        }

        // si no se encuentra bloque, podría ser error de referencia
        if (!encontrado) {
            printf(" - [Aviso] Variable %s no tiene bloque asociado.\n\n", variables[i].nombre);
        }
    }
    printf("\n");

    if (fugas == 0)
        printf("No se detectaron fugas de memoria.\n\n");
}

// elimina la variable del arreglo variables[]
void borrar_variable(char *nombre) {
    for (int i = 0; i < total_vars; i++) {
        if (strcmp(variables[i].nombre, nombre) == 0) {
            // correr todo a la izquierda
            for (int j = i; j < total_vars - 1; j++) {
                variables[j] = variables[j + 1];
            }
            total_vars--;
            return;
        }
    }
}
