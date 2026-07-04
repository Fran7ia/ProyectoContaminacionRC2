#include <stdio.h>
#include <string.h>

#include "cargar_limites.h"

int CargarLimites(
    Limites *limites
)
{
    FILE *archivo;

    char contaminante[50];

    float valor;

    archivo = fopen(
        "limites.txt",
        "r"
    );

    if(archivo == NULL)
    {
        printf(
            "\nERROR: No se pudo abrir limites.txt\n"
        );

        return 0;
    }

    fscanf(
        archivo,
        "%49[^|]|%*s\n",
        contaminante
    );

    while(
        fscanf(
            archivo,
            "%49[^|]|%f\n",
            contaminante,
            &valor
        ) == 2
    )
    {
        if(strcmp(contaminante, "CO2") == 0)
        {
            limites->co2 = valor;
        }

        if(strcmp(contaminante, "PM25") == 0)
        {
            limites->pm25 = valor;
        }

        if(strcmp(contaminante, "NO2") == 0)
        {
            limites->no2 = valor;
        }

        if(strcmp(contaminante, "SO2") == 0)
        {
            limites->so2 = valor;
        }
    }

    fclose(archivo);

    return 1;
}