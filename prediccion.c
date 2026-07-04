#include <stdio.h>
#include <string.h>

#include "prediccion.h"
#include "recomendaciones.h"

void CalcularPredicciones(
    Registro registros[],
    Limites limites
)
{
    FILE *archivo;

    int i, j;
    int indiceDia30;

    float promedioTemp, promedioViento, promedioHumedad;
    float sumaTemp, sumaViento, sumaHumedad;

    float predCO2, predSO2, predNO2, predPM25;
    float factor;

    archivo = fopen("predicciones.txt", "w");

    if(archivo == NULL)
    {
        printf("\nERROR: No se pudo crear predicciones.txt\n");
        return;
    }

    fprintf(archivo, "Zona|CO2|SO2|NO2|PM25\n");

    for(i = 0; i < MAX_ZONAS; i++)
    {
        sumaTemp = 0;
        sumaViento = 0;
        sumaHumedad = 0;

        for(
            j = i * DIAS_HISTORICOS;
            j < (i + 1) * DIAS_HISTORICOS;
            j++
        )
        {
            sumaTemp += registros[j].temperatura;
            sumaViento += registros[j].viento;
            sumaHumedad += registros[j].humedad;
        }

        promedioTemp = sumaTemp / DIAS_HISTORICOS;
        promedioViento = sumaViento / DIAS_HISTORICOS;
        promedioHumedad = sumaHumedad / DIAS_HISTORICOS;

        indiceDia30 = (i + 1) * DIAS_HISTORICOS - 1;

        predCO2 =
            registros[indiceDia30].co2 * 0.5f +
            registros[indiceDia30 - 1].co2 * 0.3f +
            registros[indiceDia30 - 2].co2 * 0.2f;

        predSO2 =
            registros[indiceDia30].so2 * 0.5f +
            registros[indiceDia30 - 1].so2 * 0.3f +
            registros[indiceDia30 - 2].so2 * 0.2f;

        predNO2 =
            registros[indiceDia30].no2 * 0.5f +
            registros[indiceDia30 - 1].no2 * 0.3f +
            registros[indiceDia30 - 2].no2 * 0.2f;

        predPM25 =
            registros[indiceDia30].pm25 * 0.5f +
            registros[indiceDia30 - 1].pm25 * 0.3f +
            registros[indiceDia30 - 2].pm25 * 0.2f;

        factor =
            1.0f +
            (registros[indiceDia30].temperatura - promedioTemp) / 100.0f -
            (registros[indiceDia30].viento - promedioViento) / 100.0f +
            (registros[indiceDia30].humedad - promedioHumedad) / 200.0f;

        if(factor < 0.1f)
        {
            factor = 0.1f;
        }

        predCO2 *= factor;
        predSO2 *= factor;
        predNO2 *= factor;
        predPM25 *= factor;

        printf("\n====================================");

        printf(
            "\nZona: %s\n",
            registros[indiceDia30].zona
        );

        printf("\nPrediccion 24 horas:\n");

        printf("CO2 : %.2f\n", predCO2);
        printf("SO2 : %.2f\n", predSO2);
        printf("NO2 : %.2f\n", predNO2);
        printf("PM25: %.2f\n", predPM25);

        fprintf(
            archivo,
            "%s|%.2f|%.2f|%.2f|%.2f\n",
            registros[indiceDia30].zona,
            predCO2,
            predSO2,
            predNO2,
            predPM25
        );

        printf("\nALERTAS:\n");

        if(predCO2 > limites.co2)
        {
            printf("CO2 supera el limite permitido.\n");
        }

        if(predPM25 > limites.pm25)
        {
            printf("PM25 supera el limite permitido.\n");
        }

        if(predNO2 > limites.no2)
        {
            printf("NO2 supera el limite permitido.\n");
        }

        if(predSO2 > limites.so2)
        {
            printf("SO2 supera el limite permitido.\n");
        }

        if(
            predCO2 <= limites.co2 &&
            predPM25 <= limites.pm25 &&
            predNO2 <= limites.no2 &&
            predSO2 <= limites.so2
        )
        {
            printf("No existen alertas.\n");
        }

        GenerarRecomendaciones(
            predSO2,
            predNO2,
            predPM25
        );
    }

    fclose(archivo);

    printf("\n====================================\n");
    printf("\nArchivo predicciones.txt creado correctamente.\n");
}