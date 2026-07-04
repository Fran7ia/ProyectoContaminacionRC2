#include <stdio.h>

#include "datos_iniciales.h"
#include "validaciones.h"

void CrearLimites()
{
    FILE *archivo;

    archivo = fopen("limites.txt", "w");

    if(archivo == NULL)
    {
        printf("\nERROR: No se pudo crear limites.txt\n");
        return;
    }

    fprintf(archivo, "Contaminante|Limite\n");

    fprintf(archivo, "CO2|1000\n");

    fprintf(archivo, "PM25|15\n");

    fprintf(archivo, "NO2|25\n");

    fprintf(archivo, "SO2|40\n");

    fclose(archivo);

    printf("\nArchivo limites.txt creado correctamente.\n");
}

void CrearHistorico()
{
    FILE *archivo;

    int zona;
    int dia;

    float co2;
    float so2;
    float no2;
    float pm25;
    float temperatura;
    float viento;
    float humedad;

    char nombres[5][50] = {
        "Belisario",
        "Centro",
        "Cotocollao",
        "Carapungo",
        "Los Chillos"
    };

    float co2Base[5] = {420, 390, 370, 250, 220};

    float so2Base[5] = {18, 16, 15, 10, 8};

    float no2Base[5] = {22, 20, 18, 12, 10};

    float pm25Base[5] = {35, 31, 29, 12, 10};

    float temperaturaBase[5] = {18.5, 17.8, 18.0, 17.2, 19.4};

    float vientoBase[5] = {3.2, 2.8, 3.5, 4.1, 3.8};

    float humedadBase[5] = {74, 76, 72, 70, 68};

    archivo = fopen("historico.txt", "w");

    if(archivo == NULL)
    {
        printf("\nERROR: No se pudo crear historico.txt\n");
        return;
    }

    fprintf(
        archivo,
        "Zona|Dia|CO2|SO2|NO2|PM25|Temperatura|Viento|Humedad\n"
    );

    /*
        Se generan automaticamente los dias 1 al 29.
        El dia 30 sera ingresado manualmente por el usuario.
    */

    for(zona = 0; zona < 5; zona++)
    {
        for(dia = 1; dia <= 29; dia++)
        {
            fprintf(
                archivo,
                "%s|%d|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f\n",

                nombres[zona],

                dia,

                co2Base[zona] - dia,

                so2Base[zona] - (dia * 0.05),

                no2Base[zona] - (dia * 0.05),

                pm25Base[zona] - (dia * 0.10),

                temperaturaBase[zona] + (dia * 0.03),

                vientoBase[zona] + (dia * 0.02),

                humedadBase[zona] - (dia * 0.10)
            );
        }

        printf("\n========================================\n");
        printf("Ingreso manual de datos del DIA\n");
        printf("Zona: %s\n", nombres[zona]);
        printf("========================================\n");

        leerFloat(
            "Ingrese CO2 del dia: ",
            0.0f,
            2000.0f,
            &co2
        );

        leerFloat(
            "Ingrese SO2 del dia: ",
            0.0f,
            500.0f,
            &so2
        );

        leerFloat(
            "Ingrese NO2 del dia: ",
            0.0f,
            500.0f,
            &no2
        );

        leerFloat(
            "Ingrese PM25 del dia: ",
            0.0f,
            500.0f,
            &pm25
        );

        leerFloat(
            "Ingrese temperatura del dia: ",
            -10.0f,
            40.0f,
            &temperatura
        );

        leerFloat(
            "Ingrese velocidad del viento del dia: ",
            0.0f,
            50.0f,
            &viento
        );

        leerFloat(
            "Ingrese humedad del dia: ",
            0.0f,
            100.0f,
            &humedad
        );

        fprintf(
            archivo,
            "%s|30|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f|%.2f\n",

            nombres[zona],

            co2,

            so2,

            no2,

            pm25,

            temperatura,

            viento,

            humedad
        );
    }

    fclose(archivo);

    printf("\nArchivo historico.txt creado correctamente.\n");
}