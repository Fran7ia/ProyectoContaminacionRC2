#include <stdio.h>
#include <string.h>

#include "promedios.h"

void CalcularPromedios(Registro registros[], int cantidad)
{
    char zonas[5][50] ={"Belisario", "Centro", "Cotocollao", "Carapungo", "Los Chillos"};

    int i;
    int j;
    int contador;
    float sumaCO2;
    float sumaSO2;
    float sumaNO2;
    float sumaPM25;

    for(i = 0; i < MAX_ZONAS; i++)
    {
        sumaCO2 = 0;
        sumaSO2 = 0;
        sumaNO2 = 0;
        sumaPM25 = 0;
        contador = 0;

        for(j = 0; j < cantidad; j++)
        {
            if(strcmp(registros[j].zona, zonas[i]) == 0)
            {
                sumaCO2 += registros[j].co2;
                sumaSO2 += registros[j].so2;
                sumaNO2 += registros[j].no2;
                sumaPM25 += registros[j].pm25;

                contador++;
            }
        }

        printf("\n====================================\n");

        printf("Zona: %s\n", zonas[i]);

        printf("CO2 promedio: %.2f\n", sumaCO2 / contador);

        printf("SO2 promedio: %.2f\n", sumaSO2 / contador);

        printf("NO2 promedio: %.2f\n", sumaNO2 / contador);

        printf("PM25 promedio: %.2f\n", sumaPM25 / contador);}

        printf("\n====================================\n");
}