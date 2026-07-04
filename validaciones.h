#ifndef VALIDACIONES_H
#define VALIDACIONES_H

void limpiarSalto(char cadena[]);

void limpiarBuffer();

int cadenaVacia(const char cadena[]);

int soloLetrasEspacios(const char cadena[]);

int convertirEntero(const char cadena[], int *numero);

int convertirFloat(const char cadena[], float *numero);

void leerEntero(
    const char mensaje[],
    int minimo,
    int maximo,
    int *destino
);

void leerFloat(
    const char mensaje[],
    float minimo,
    float maximo,
    float *destino
);

void leerTexto(
    const char mensaje[],
    char destino[],
    int tamanio
);

void leerNombre(
    const char mensaje[],
    char destino[],
    int tamanio
);

#endif