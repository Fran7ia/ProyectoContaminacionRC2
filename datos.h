#ifndef DATOS_H
#define DATOS_H

#define MAX_ZONAS 5
#define DIAS_HISTORICOS 30

typedef struct
{
    char zona[50];

    float co2;
    float so2;
    float no2;
    float pm25;

    float temperatura;
    float viento;
    float humedad;

} Registro;

typedef struct
{
    float co2;
    float pm25;
    float no2;
    float so2;

} Limites;

typedef struct
{
    char zona[50];

    float co2;
    float so2;
    float no2;
    float pm25;

} Prediccion;

#endif