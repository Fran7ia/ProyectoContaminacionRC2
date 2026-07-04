#include <stdio.h>

#include "reporte.h"

void GenerarReporte(
    Registro registros[],
    Limites limites
)
{
    Prediccion predicciones[MAX_ZONAS];

    FILE *archivo;
    FILE *archivoPred;

    int i, j, ultimo;

    float sumaCO2, sumaSO2, sumaNO2, sumaPM25;

    float promedioCO2, promedioSO2, promedioNO2, promedioPM25;

    char encabezado[100];

    archivo = fopen(
        "reporte.txt",
        "w"
    );

    if(archivo == NULL)
    {
        printf(
            "\nERROR: No se pudo crear reporte.txt\n"
        );

        return;
    }

    archivoPred = fopen(
        "predicciones.txt",
        "r"
    );

    if(archivoPred == NULL)
    {
        printf(
            "\nERROR: No se pudo abrir predicciones.txt\n"
        );

        fclose(archivo);

        return;
    }

    fgets(
        encabezado,
        sizeof(encabezado),
        archivoPred
    );

    for(i = 0; i < MAX_ZONAS; i++)
    {
        fscanf(
            archivoPred,
            "%49[^|]|%f|%f|%f|%f\n",
            predicciones[i].zona,
            &predicciones[i].co2,
            &predicciones[i].so2,
            &predicciones[i].no2,
            &predicciones[i].pm25
        );
    }

    fclose(archivoPred);

    fprintf(
        archivo,
        "REPORTE DE CONTAMINACION DEL AIRE\n\n"
    );

    fprintf(
        archivo,
        "LIMITES UTILIZADOS\n"
    );

    fprintf(
        archivo,
        "CO2 = %.2f\n",
        limites.co2
    );

    fprintf(
        archivo,
        "PM25 = %.2f\n",
        limites.pm25
    );

    fprintf(
        archivo,
        "NO2 = %.2f\n",
        limites.no2
    );

    fprintf(
        archivo,
        "SO2 = %.2f\n\n",
        limites.so2
    );

    for(i = 0; i < MAX_ZONAS; i++)
    {
        sumaCO2 = 0;
        sumaSO2 = 0;
        sumaNO2 = 0;
        sumaPM25 = 0;

        for(
            j = i * DIAS_HISTORICOS;
            j < (i + 1) * DIAS_HISTORICOS;
            j++
        )
        {
            sumaCO2 += registros[j].co2;

            sumaSO2 += registros[j].so2;

            sumaNO2 += registros[j].no2;

            sumaPM25 += registros[j].pm25;
        }

        promedioCO2 =
            sumaCO2 / DIAS_HISTORICOS;

        promedioSO2 =
            sumaSO2 / DIAS_HISTORICOS;

        promedioNO2 =
            sumaNO2 / DIAS_HISTORICOS;

        promedioPM25 =
            sumaPM25 / DIAS_HISTORICOS;

        ultimo =
            (i + 1) * DIAS_HISTORICOS - 1;

        fprintf(
            archivo,
            "====================================\n"
        );

        fprintf(
            archivo,
            "Zona: %s\n\n",
            registros[ultimo].zona
        );

        fprintf(
            archivo,
            "PROMEDIOS HISTORICOS\n"
        );

        fprintf(
            archivo,
            "CO2 : %.2f\n",
            promedioCO2
        );

        fprintf(
            archivo,
            "SO2 : %.2f\n",
            promedioSO2
        );

        fprintf(
            archivo,
            "NO2 : %.2f\n",
            promedioNO2
        );

        fprintf(
            archivo,
            "PM25: %.2f\n\n",
            promedioPM25
        );

        fprintf(
            archivo,
            "MONITOREO ACTUAL\n"
        );

        fprintf(
            archivo,
            "CO2 : %.2f\n",
            registros[ultimo].co2
        );

        fprintf(
            archivo,
            "SO2 : %.2f\n",
            registros[ultimo].so2
        );

        fprintf(
            archivo,
            "NO2 : %.2f\n",
            registros[ultimo].no2
        );

        fprintf(
            archivo,
            "PM25: %.2f\n\n",
            registros[ultimo].pm25
        );

        fprintf(
            archivo,
            "PREDICCION 24 HORAS\n"
        );

        fprintf(
            archivo,
            "CO2 : %.2f\n",
            predicciones[i].co2
        );

        fprintf(
            archivo,
            "SO2 : %.2f\n",
            predicciones[i].so2
        );

        fprintf(
            archivo,
            "NO2 : %.2f\n",
            predicciones[i].no2
        );

        fprintf(
            archivo,
            "PM25: %.2f\n\n",
            predicciones[i].pm25
        );

        fprintf(
            archivo,
            "ALERTAS\n"
        );

        if(predicciones[i].co2 > limites.co2)
        {
            fprintf(
                archivo,
                "- CO2 supera el limite permitido\n"
            );
        }

        if(predicciones[i].pm25 > limites.pm25)
        {
            fprintf(
                archivo,
                "- PM25 supera el limite permitido\n"
            );
        }

        if(predicciones[i].no2 > limites.no2)
        {
            fprintf(
                archivo,
                "- NO2 supera el limite permitido\n"
            );
        }

        if(predicciones[i].so2 > limites.so2)
        {
            fprintf(
                archivo,
                "- SO2 supera el limite permitido\n"
            );
        }

        if(
            predicciones[i].co2 <= limites.co2 &&
            predicciones[i].pm25 <= limites.pm25 &&
            predicciones[i].no2 <= limites.no2 &&
            predicciones[i].so2 <= limites.so2
        )
        {
            fprintf(
                archivo,
                "- No existen alertas\n"
            );
        }

        fprintf(
            archivo,
            "\nRECOMENDACIONES\n"
        );

        if(predicciones[i].pm25 > limites.pm25)
        {
            fprintf(
                archivo,
                "- Reducir el trafico vehicular\n"
            );

            fprintf(
                archivo,
                "- Evitar actividades al aire libre\n"
            );
        }

        if(predicciones[i].no2 > limites.no2)
        {
            fprintf(
                archivo,
                "- Controlar emisiones vehiculares\n"
            );
        }

        if(predicciones[i].so2 > limites.so2)
        {
            fprintf(
                archivo,
                "- Reducir actividades industriales\n"
            );
        }

        if(
            predicciones[i].co2 <= limites.co2 &&
            predicciones[i].pm25 <= limites.pm25 &&
            predicciones[i].no2 <= limites.no2 &&
            predicciones[i].so2 <= limites.so2
        )
        {
            fprintf(
                archivo,
                "- No se requieren medidas adicionales\n"
            );
        }

        fprintf(
            archivo,
            "\n\n"
        );
    }

    fclose(archivo);

    printf(
        "\nArchivo reporte.txt creado correctamente.\n"
    );
}