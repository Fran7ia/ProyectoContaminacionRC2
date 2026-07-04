#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "validaciones.h"

void limpiarBuffer()
{
    int c;

    while((c = getchar()) != '\n' && c != EOF);
}

void limpiarSalto(char cadena[])
{
    int longitud = strlen(cadena);

    if(longitud > 0 && cadena[longitud - 1] == '\n')
    {
        cadena[longitud - 1] = '\0';
    }
}

int cadenaVacia(const char cadena[])
{
    int i = 0;

    while(cadena[i] != '\0')
    {
        if(!isspace((unsigned char)cadena[i]))
        {
            return 0;
        }

        i++;
    }

    return 1;
}

int soloLetrasEspacios(const char cadena[])
{
    int i = 0;

    while(cadena[i] != '\0')
    {
        if(
            !isalpha((unsigned char)cadena[i]) &&
            !isspace((unsigned char)cadena[i])
        )
        {
            return 0;
        }

        i++;
    }

    return 1;
}

int convertirEntero(const char cadena[], int *numero)
{
    int i = 0;

    int signo = 1;

    int resultado = 0;

    if(cadena[0] == '-')
    {
        signo = -1;

        i++;

        if(cadena[i] == '\0')
        {
            return 0;
        }
    }

    while(cadena[i] != '\0')
    {
        if(!isdigit((unsigned char)cadena[i]))
        {
            return 0;
        }

        resultado = resultado * 10 + (cadena[i] - '0');

        i++;
    }

    *numero = resultado * signo;

    return 1;
}

int convertirFloat(const char cadena[], float *numero)
{
    int i = 0;

    int signo = 1;

    int tienePunto = 0;

    int parteEntera = 0;

    float parteDecimal = 0.0f;

    float divisor = 10.0f;

    if(cadena[0] == '-')
    {
        signo = -1;

        i++;

        if(cadena[i] == '\0')
        {
            return 0;
        }
    }

    while(cadena[i] != '\0')
    {
        if(cadena[i] == '.')
        {
            if(tienePunto)
            {
                return 0;
            }

            tienePunto = 1;
        }
        else if(isdigit((unsigned char)cadena[i]))
        {
            if(!tienePunto)
            {
                parteEntera =
                    parteEntera * 10 + (cadena[i] - '0');
            }
            else
            {
                parteDecimal =
                    parteDecimal +
                    (cadena[i] - '0') / divisor;

                divisor *= 10.0f;
            }
        }
        else
        {
            return 0;
        }

        i++;
    }

    if(strcmp(cadena, ".") == 0 || strcmp(cadena, "-.") == 0)
    {
        return 0;
    }

    *numero = (parteEntera + parteDecimal) * signo;

    return 1;
}

void leerEntero(
    const char mensaje[],
    int minimo,
    int maximo,
    int *destino
)
{
    char buffer[100];

    int numero;

    while(1)
    {
        printf("%s", mensaje);

        if(fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            printf("\nERROR: Problema de lectura.\n");

            continue;
        }

        if(strchr(buffer, '\n') == NULL)
        {
            printf("\nERROR: Entrada demasiado larga.\n");

            limpiarBuffer();

            continue;
        }

        limpiarSalto(buffer);

        if(cadenaVacia(buffer))
        {
            printf("\nERROR: Entrada vacia.\n");

            continue;
        }

        if(!convertirEntero(buffer, &numero))
        {
            printf("\nERROR: Solo numeros enteros.\n");

            continue;
        }

        if(numero < minimo || numero > maximo)
        {
            printf(
                "\nERROR: El numero debe estar entre %d y %d.\n",
                minimo,
                maximo
            );

            continue;
        }

        *destino = numero;

        return;
    }
}

void leerFloat(
    const char mensaje[],
    float minimo,
    float maximo,
    float *destino
)
{
    char buffer[100];

    float numero;

    while(1)
    {
        printf("%s", mensaje);

        if(fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            printf("\nERROR: Problema de lectura.\n");

            continue;
        }

        if(strchr(buffer, '\n') == NULL)
        {
            printf("\nERROR: Entrada demasiado larga.\n");

            limpiarBuffer();

            continue;
        }

        limpiarSalto(buffer);

        if(cadenaVacia(buffer))
        {
            printf("\nERROR: Entrada vacia.\n");

            continue;
        }

        if(!convertirFloat(buffer, &numero))
        {
            printf("\nERROR: Decimal invalido.\n");

            continue;
        }

        if(numero < minimo || numero > maximo)
        {
            printf(
                "\nERROR: El numero debe estar entre %.2f y %.2f.\n",
                minimo,
                maximo
            );

            continue;
        }

        *destino = numero;

        return;
    }
}

void leerTexto(
    const char mensaje[],
    char destino[],
    int tamanio
)
{
    while(1)
    {
        printf("%s", mensaje);

        if(fgets(destino, tamanio, stdin) == NULL)
        {
            printf("\nERROR: Problema de lectura.\n");

            continue;
        }

        if(strchr(destino, '\n') == NULL)
        {
            printf(
                "\nERROR: Texto demasiado largo. Maximo %d caracteres.\n",
                tamanio - 1
            );

            limpiarBuffer();

            continue;
        }

        limpiarSalto(destino);

        if(cadenaVacia(destino))
        {
            printf("\nERROR: Campo vacio.\n");

            continue;
        }

        return;
    }
}

void leerNombre(
    const char mensaje[],
    char destino[],
    int tamanio
)
{
    while(1)
    {
        printf("%s", mensaje);

        if(fgets(destino, tamanio, stdin) == NULL)
        {
            printf("\nERROR: Problema de lectura.\n");

            continue;
        }

        if(strchr(destino, '\n') == NULL)
        {
            printf(
                "\nERROR: Nombre demasiado largo. Maximo %d caracteres.\n",
                tamanio - 1
            );

            limpiarBuffer();

            continue;
        }

        limpiarSalto(destino);

        if(cadenaVacia(destino))
        {
            printf("\nERROR: Nombre vacio.\n");

            continue;
        }

        if(!soloLetrasEspacios(destino))
        {
            printf(
                "\nERROR: Solo se permiten letras y espacios.\n"
            );

            continue;
        }

        return;
    }
}