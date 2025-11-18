# Simulación de Administración de Memoria Dinámica en C

Proyecto desarrollado para el curso **Principios de Sistemas Operativos**
**Profesor:** Kenneth Obando Rodríguez
**Estudiantes:** *[Pablo Mesén Alvarado, Luis Urbina Salazar]*
**Instituto Tecnológico de Costa Rica – Sede Central Cartago*

---

## Descripción General

Este programa simula la **gestión dinámica de memoria** utilizando las funciones estándar de C (`malloc`, `calloc`, `realloc`, `free`) y los algoritmos de asignación **First-Fit**, **Best-Fit** y **Worst-Fit**.
El sistema lee un archivo de texto con instrucciones de operaciones de memoria (`ALLOC`, `FREE`, `REALLOC`, `PRINT`) y ejecuta dichas operaciones sobre un bloque de memoria simulado de tamaño fijo.

También permite observar fenómenos comunes como:
- **Fragmentación de memoria**
- **Fugas de memoria**

---

## Estructura del Proyecto

```
├── include/
│   └── functions.h
├── src/
│   ├── algorithms.c
│   ├── functions.c
│   └── main.c
├── test_files/
│   └── test1.txt
└── README.md
```

### Descripción de Archivos

| Archivo | Descripción |
|----------|--------------|
| `functions.h` | Contiene las estructuras, constantes, variables globales y prototipos de funciones. |
| `algorithms.c` | Implementa los tres algoritmos de asignación de memoria: **First-Fit**, **Best-Fit** y **Worst-Fit**. |
| `functions.c` | Implementa la lógica principal del simulador: asignación (`ALLOC`), liberación (`FREE`), reasignación (`REALLOC`), lectura de archivo y reporte de fugas. |
| `main.c` | Archivo principal. Procesa los argumentos, inicializa la memoria, ejecuta las instrucciones y muestra el reporte final. |
| `test_files/test1.txt` | Archivo de entrada con comandos de prueba. |

---

##  Compilación

### En Linux / macOS / En Windows (PowerShell o CMD)

```bash
gcc src/*.c -Iinclude -o main
```

---

## ▶️ Ejecución

El programa recibe **dos argumentos**:

```bash
./main <ruta_del_archivo_de_entrada> <modo>
```

### Parámetros:

| Argumento | Descripción |
|------------|--------------|
| `<ruta_del_archivo_de_entrada>` | Archivo con las instrucciones (`ALLOC`, `FREE`, etc.). |
| `<modo>` | 1 = First Fit, 2 = Best Fit, 3 = Worst Fit |

### Ejemplo:

```bash
./main test_files/test1.txt 1
```

---

## Formato del Archivo de Entrada

El archivo debe contener una lista de operaciones, por ejemplo:

```txt
# Simulación de fragmentación
ALLOC A 100
ALLOC B 200
FREE A
ALLOC C 50
PRINT

# Simulación de fuga de memoria
ALLOC D 300
ALLOC E 400
FREE E
PRINT
```

### Comandos disponibles:

| Comando | Descripción |
|----------|--------------|
| `ALLOC <nombre> <tamaño>` | Asigna un bloque de memoria del tamaño indicado. |
| `REALLOC <nombre> <nuevo_tamaño>` | Cambia el tamaño de un bloque previamente asignado. |
| `FREE <nombre>` | Libera el bloque asociado a la variable indicada. |
| `PRINT` | Muestra el estado actual de la memoria. |
| `#` | Las líneas que comienzan con `#` son comentarios y se ignoran. |

---

## Algoritmos de Asignación

| Algoritmo | Descripción |
|------------|--------------|
| **First-Fit** | Selecciona el primer bloque libre que tenga espacio suficiente. |
| **Best-Fit** | Selecciona el bloque libre más pequeño que pueda contener la solicitud. |
| **Worst-Fit** | Selecciona el bloque libre más grande disponible. |

---

## Conceptos Simulados

- **Fragmentación externa:** huecos libres entre bloques ocupados que no pueden ser usados eficientemente.
- **Fuga de memoria:** bloques que permanecen ocupados al finalizar el programa (sin `FREE` ejecutado).

---

## Video de documentación en YouTube: 

Link: https://youtu.be/accktVg0jnI

---

## 🧾 Créditos

Proyecto elaborado por **[Pablo Mesén Alvarado, Luis Urbina Salazar]**
Curso: **Principios de Sistemas Operativos**
**Instituto Tecnológico de Costa Rica – 2025**
