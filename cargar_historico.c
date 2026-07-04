#include <stdio.h>

#include "cargar_historico.h"

int CargarHistorico(Registro registros[], int *cantidad)
{
    FILE *archivo;
    char linea[200];
    int dia;
    *cantidad = 0;

    archivo = fopen("historico.txt", "r");

    if(archivo == NULL)
    {
        printf("\nERROR: No se pudo abrir historico.txt\n");
        return 0;
    }

    fgets(linea, sizeof(linea), archivo);

    while(fgets(linea, sizeof(linea), archivo) != NULL)
    {
        sscanf(linea, "%49[^|]|%d|%f|%f|%f|%f|%f|%f|%f",

            registros[*cantidad].zona,
            &dia,
            &registros[*cantidad].co2,
            &registros[*cantidad].so2,
            &registros[*cantidad].no2,
            &registros[*cantidad].pm25,
            &registros[*cantidad].temperatura,
            &registros[*cantidad].viento,
            &registros[*cantidad].humedad
        );

        (*cantidad)++;
    }

    fclose(archivo);

    return 1;
}