#include <stdio.h>

#include "recomendaciones.h"

void GenerarRecomendaciones(
    float so2,
    float no2,
    float pm25
)
{
    printf("\nRECOMENDACIONES:\n");

    if(pm25 > 15)
    {
        printf(
            "- Reducir el trafico vehicular.\n"
        );

        printf(
            "- Evitar actividades al aire libre.\n"
        );
    }

    if(no2 > 25)
    {
        printf(
            "- Controlar emisiones vehiculares.\n"
        );
    }

    if(so2 > 40)
    {
        printf(
            "- Reducir actividades industriales.\n"
        );

        printf(
            "- Supervisar industrias de la zona.\n"
        );
    }

    if(
        pm25 <= 15 &&
        no2 <= 25 &&
        so2 <= 40
    )
    {
        printf(
            "- No se requieren medidas adicionales.\n"
        );
    }
}