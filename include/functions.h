#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>

#define MEM_SIZE 1024
#define MAX_VARS 100

// ===== Estructuras =====
typedef struct {
    char nombre[20];
    int inicio;
    int tamano;
    int libre; // 1 = libre, 0 = ocupado
} Bloque;

typedef struct {
    char nombre[20];
    int inicio;
    int tamano;
} Variable;

// ===== Variables globales =====
extern char *memoria;
extern Bloque bloques[MAX_VARS];
extern Variable variables[MAX_VARS];
extern int total_bloques;
extern int total_vars;

// ===== Inicialización y util =====
void inicializar_memoria(void);
void imprimir_estado(void);

// ===== Algoritmos de asignación =====
int first_fit(int tamano);
int best_fit(int tamano);
int worst_fit(int tamano);

// ===== Operaciones principales =====
void alloc_mem(char *nombre, int tamano, int modo);
void free_mem(char *nombre);
void borrar_variable(char *nombre);
void realloc_mem(char *nombre, int nuevo_tamano, int modo);

// ===== Lectura de archivo =====
void leer_archivo(const char *archivo, int modo);

// ===== Reporte de fugas =====
void reporte_fugas(void);

#endif
