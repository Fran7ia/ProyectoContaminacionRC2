#include <stdio.h>

#include "monitoreo_actual.h"

void MostrarMonitoreoActual(
    Registro registros[],
    Limites limites
)
{
    int i, ultimo;

    printf(
        "\n===================================="
    );

    printf(
        "\nMONITOREO ACTUAL\n"
    );

    printf(
        "====================================\n"
    );

    for(i = 0; i < MAX_ZONAS; i++)
    {
        ultimo =
            (i + 1) * DIAS_HISTORICOS - 1;

        printf(
            "\nZona: %s\n",
            registros[ultimo].zona
        );

        printf(
            "\nCONTAMINACION ACTUAL:\n"
        );

        printf(
            "CO2 : %.2f\n",
            registros[ultimo].co2
        );

        printf(
            "SO2 : %.2f\n",
            registros[ultimo].so2
        );

        printf(
            "NO2 : %.2f\n",
            registros[ultimo].no2
        );

        printf(
            "PM25: %.2f\n",
            registros[ultimo].pm25
        );

        printf(
            "\nESTADO:\n"
        );

        if(registros[ultimo].co2 > limites.co2)
        {
            printf(
                "CO2 supera el limite permitido.\n"
            );
        }
        else
        {
            printf(
                "CO2 dentro del limite.\n"
            );
        }

        if(registros[ultimo].pm25 > limites.pm25)
        {
            printf(
                "PM25 supera el limite permitido.\n"
            );
        }
        else
        {
            printf(
                "PM25 dentro del limite.\n"
            );
        }

        if(registros[ultimo].no2 > limites.no2)
        {
            printf(
                "NO2 supera el limite permitido.\n"
            );
        }
        else
        {
            printf(
                "NO2 dentro del limite.\n"
            );
        }

        if(registros[ultimo].so2 > limites.so2)
        {
            printf(
                "SO2 supera el limite permitido.\n"
            );
        }
        else
        {
            printf(
                "SO2 dentro del limite.\n"
            );
        }

        printf(
            "\n------------------------------------\n"
        );
    }
}