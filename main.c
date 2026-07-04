#include <stdio.h>

#include "datos.h"
#include "datos_iniciales.h"
#include "cargar_historico.h"
#include "cargar_limites.h"
#include "promedios.h"
#include "monitoreo_actual.h"
#include "prediccion.h"
#include "reporte.h"
#include "validaciones.h"

int main()
{
    Registro registros[MAX_ZONAS * DIAS_HISTORICOS];
    Limites limites;

    int cantidad = 0;
    int opcion;

    int prediccionesGeneradas = 0;
    int limitesOK = 0;
    int datosOK = 0;

    CrearLimites();
    CrearHistorico();

    limitesOK = CargarLimites(&limites);

    if(!limitesOK)
    {
        printf("\nERROR: No se pudieron cargar los limites.\n");
        return 1;
    }

    datosOK = CargarHistorico(registros, &cantidad);

    if(!datosOK || cantidad <= 0)
    {
        printf("\nERROR: No se pudieron cargar los datos historicos.\n");
        return 1;
    }

    do
    {
        printf("\n====================================");
        printf("\n SISTEMA DE GESTION DE CONTAMINACION");
        printf("\n====================================");
        printf("\n1. Mostrar promedios historicos");
        printf("\n2. Mostrar monitoreo actual");
        printf("\n3. Calcular predicciones");
        printf("\n4. Generar reporte");
        printf("\n5. Salir");
        printf("\n====================================\n");

        leerEntero("Seleccione una opcion: ", 1, 5, &opcion);

        switch(opcion)
        {
            case 1:
                if(!datosOK || cantidad <= 0)
                {
                    printf("\nERROR: No hay datos historicos cargados.\n");
                    break;
                }

                CalcularPromedios(registros, cantidad);
                break;

            case 2:
                if(!datosOK || !limitesOK)
                {
                    printf("\nERROR: No hay datos suficientes para monitoreo.\n");
                    break;
                }

                MostrarMonitoreoActual(registros, limites);
                break;

            case 3:
                if(!datosOK || !limitesOK)
                {
                    printf("\nERROR: No hay datos suficientes para predicciones.\n");
                    break;
                }

                CalcularPredicciones(registros, limites);

                prediccionesGeneradas = 1;

                break;
            case 4:

                if(!datosOK || !limitesOK)
                {
                    printf("\nERROR: No hay datos suficientes para generar reporte.\n");
                    break;
                }

                if(!prediccionesGeneradas)
                {
                    printf("\nERROR: Debe calcular las predicciones antes de generar el reporte.\n");
                    break;
                }

                GenerarReporte(registros, limites);
                break;

            case 5:
                printf("\nPrograma finalizado.\n");
                break;
        }

    } while(opcion != 5);

    return 0;
}