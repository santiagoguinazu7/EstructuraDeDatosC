#ifndef UNI_LSO_H
#define UNI_LSO_H

#define MAS_INF 999999999

#include "ABB.h"

typedef struct
{
    int ultimo;
    prestador prestadores[111];
} LSO;

void initLSO(LSO *lista)
{
    lista->ultimo = 0;
    lista->prestadores[(*lista).ultimo].dni = MAS_INF;
}

// Entrega el indice de la lista en pos el cual contiene dniBusqueda.
void localizar(prestador prestadores[], int dniB, int *exito, int *pos)
{
    int indice = 0;
    while (prestadores[indice].dni < dniB)
    {
        indice++;
    }
    *(exito) = (prestadores[indice].dni == dniB);
    *(pos) = indice;
}

// Modifica los campos indicados del prestador identificado por dni.
void modificar(LSO *listaPrestadores, int dni, int *exito)
{
    if ((*(listaPrestadores)).ultimo == 0)
    {
        *exito = -1;
    }
    else
    {
        int pos = 0;
        localizar((*(listaPrestadores)).prestadores, dni, exito, &pos);
        if (!*(exito))
        {
            *(exito) = 0;
        }
        else
        {
            int opcion;
            do
            {
                printf("--------------------------------\n");
                printf("Seleccione el campo a modificar:\n");
                printf("--------------------------------\n");
                printf("1. Nombre\n");
                printf("2. Servicio\n");
                printf("3. Direccion\n");
                printf("4. Telefono\n");
                printf("5. Mail\n");
                printf("6. Todos los campos\n");
                printf("7. Salir\n");
                printf("--------------------------------\n");
                scanf("%d", &opcion);
                fflush(stdin);

                switch (opcion)
                {
                    case (1):
                    {
                        printf("--------------------------------\n");
                        printf("    Ingrese el nuevo nombre: \n");
                        printf("--------------------------------\n");
                        fgets((*(listaPrestadores)).prestadores[pos].nombre, sizeof(((prestador){}).nombre), stdin);
                        (*(listaPrestadores)).prestadores[pos].nombre[strlen((*(listaPrestadores)).prestadores[pos].nombre) - 1] = '\0';
                        fflush(stdin);
                        break;
                    }
                    case (2):
                    {
                        printf("--------------------------------\n");
                        printf("    Ingrese el nuevo servicio: \n");
                        printf("--------------------------------\n");

                        fgets((*(listaPrestadores)).prestadores[pos].servicios, sizeof(((prestador){}).servicios),
                              stdin);
                        (*(listaPrestadores)).prestadores[pos].servicios[strlen((*(listaPrestadores)).prestadores[pos].servicios) - 1] = '\0';

                        fflush(stdin);
                        break;
                    }
                    case (3):
                    {
                        printf("--------------------------------\n");
                        printf("    Ingrese el nuevo domicilio: \n");
                        printf("--------------------------------\n");
                        scanf("%s", (*(listaPrestadores)).prestadores[pos].domicilio);
                        fflush(stdin);
                        break;
                    }
                    case (4):
                    {
                        printf("------------------------------------\n");
                        printf("Ingrese el nuevo numero de telefono: \n");
                        printf("------------------------------------\n");
                        scanf("%s", (*(listaPrestadores)).prestadores[pos].numeroTel);
                        fflush(stdin);
                        break;
                    }
                    case (5):
                    {
                        printf("----------------------\n");
                        printf("Ingrese el nuevo mail: \n");
                        printf("----------------------\n");
                        scanf("%s", (*(listaPrestadores)).prestadores[pos].mail);
                        fflush(stdin);
                        break;
                    }
                    case (6):
                    {
                        printf("-------------------------\n");
                        printf("Ingrese el nuevo nombre: \n");
                        printf("-------------------------\n");
                        scanf("%s", (*(listaPrestadores)).prestadores[pos].nombre);
                        fflush(stdin);

                        printf("--------------------------\n");
                        printf("Ingrese el nuevo servicio: \n");
                        printf("--------------------------\n");
                        scanf("%s", (*(listaPrestadores)).prestadores[pos].servicios);
                        fflush(stdin);

                        printf("----------------------------\n");
                        printf("Ingrese el nuevo domicilio: \n");
                        printf("----------------------------\n");
                        scanf("%s", (*(listaPrestadores)).prestadores[pos].domicilio);
                        fflush(stdin);

                        printf("-------------------------------------\n");
                        printf("Ingrese el nuevo numero de telefono: \n");
                        printf("-------------------------------------\n");
                        scanf("%s", (*(listaPrestadores)).prestadores[pos].numeroTel);
                        fflush(stdin);

                        printf("----------------------\n");
                        printf("Ingrese el nuevo mail: \n");
                        printf("----------------------\n");
                        scanf("%s", (*(listaPrestadores)).prestadores[pos].mail);
                        fflush(stdin);

                        break;
                    }
                    case (7):
                    {
                        printf("Saliendo del menu de modificacion...\n");
                        break;
                    }
                    default:
                    {
                        printf("Opcion invalida\n");
                        break;
                    }
                }
            } while (opcion != 7);

            *(exito) = 1;
        }
    }
}

// Entrega un prestador dado un dniBusqueda.
prestador evocar(prestador prestadores[], int dniB, int *exito)
{
    int indice = 0;
    localizar(prestadores, dniB, exito, &indice);

    if (*(exito))
    {
        return prestadores[indice];
    }
}

// Retorna 1 si los dos prestadores son iguales, retorna 0 si hay algun campo distinto.
int compara_prestadores(prestador prestadorA, prestador prestadorB)
{
    int exito = 1;

    if (prestadorA.dni == prestadorB.dni)
        exito = 0;
    if (!strcmp(prestadorA.nombre, prestadorB.nombre))
        exito = 0;
    if (!strcmp(prestadorA.domicilio, prestadorB.domicilio))
        exito = 0;
    if (!strcmp(prestadorA.mail, prestadorB.mail))
        exito = 0;
    if (!strcmp(prestadorA.numeroTel, prestadorB.numeroTel))
        exito = 0;
    if (!strcmp(prestadorA.servicios, prestadorB.servicios))
        exito = 0;

    return exito;
}

// Da de alta en un nuevoPres y lo agrega a la listaPrestadores.
void alta(LSO *listaPrestadores, prestador nuevoPres, int *exito)
{
    int pos = 0;

    if ((*(listaPrestadores)).ultimo == 110)
    {
        // Lista llena.
        *(exito) = -3;
    }
    else
    {
        localizar((*(listaPrestadores)).prestadores, nuevoPres.dni, exito, &pos);

        if (*(exito))
        {

            *(exito) = 0;

            if (compara_prestadores((*(listaPrestadores)).prestadores[pos], nuevoPres))
            {
                // El prestador ya existe en la estructura.
                *(exito) = -1;
            }
            else
            {
                // El dni ya existe en la estructura.
                *(exito) = -2;
            }
        }
        else if (!*(exito))
        {

            if ((*(listaPrestadores)).ultimo < 110)
            {
                int i;

                for (i = (*(listaPrestadores)).ultimo; i >= pos; i--)
                {
                    (*(listaPrestadores)).prestadores[i + 1] = (*(listaPrestadores)).prestadores[i];
                }

                (*listaPrestadores).prestadores[pos] = nuevoPres;
                (*(listaPrestadores)).ultimo++;
                *(exito) = 1;
            }
        }
    }
}

// Carga del archivo prestadores.txt a la lista.
void memorizacion_previa(LSO *listaPrestadores, int *exito)
{
    prestador presAux;
    int dni = 0;

    FILE *archivo = fopen("prestadores.txt", "r");
    if (archivo == NULL)
    {
        printf("Error: en la apertura del archivo de prestadores.\n");
        exit(1);
    }

    if (listaPrestadores->ultimo == 110)
    {
        printf("-----------------------------------\n");
        printf("     La estructura esta llena.     \n");
        printf("-----------------------------------\n");
        Sleep(250);
        *exito = 0;
        fclose(archivo);
        return;
    }
    while (!(feof(archivo)) && listaPrestadores->ultimo < 110)
    {
        fscanf(archivo, "%d\n", &dni);
        presAux.dni = dni;

        if (presAux.dni < MAS_INF)
        {

            fgets(presAux.nombre, sizeof(presAux.nombre), archivo);
            strtok(presAux.nombre, "\n");

            fgets(presAux.servicios, sizeof(presAux.servicios), archivo);
            strtok(presAux.servicios, "\n");

            fgets(presAux.domicilio, sizeof(presAux.domicilio), archivo);
            strtok(presAux.domicilio, "\n");

            fgets(presAux.mail, sizeof(presAux.mail), archivo);
            strtok(presAux.mail, "\n");

            fgets(presAux.numeroTel, sizeof(presAux.numeroTel), archivo);
            strtok(presAux.numeroTel, "\n");

            alta(listaPrestadores, presAux, exito);

            switch (*exito)
            {
                case 1:
                    break; // Prestador agregado correctamente
                case -1:
                    printf("-----------------------------------\n");
                    printf("El prestador ya existe en la lista.\n");
                    printf("-----------------------------------\n");
                    Sleep(250);
                    break;
                case -2:
                    printf("-----------------------------------\n");
                    printf("El DNI ya existe en la lista.\n");
                    printf("-----------------------------------\n");
                    Sleep(250);
                    break;
                default:
                    printf("Error desconocido en la operacion de alta.\n");
                    break;
            }
        }
        else
        {

            printf("-------------------------------------\n");
            printf("El DNI leido del archivo es invalido.\n");
            printf("-------------------------------------\n");
            Sleep(250);

            fgets(presAux.nombre, sizeof(presAux.nombre), archivo);
            fgets(presAux.servicios, sizeof(presAux.servicios), archivo);
            fgets(presAux.domicilio, sizeof(presAux.domicilio), archivo);
            fgets(presAux.mail, sizeof(presAux.mail), archivo);
            fgets(presAux.numeroTel, sizeof(presAux.numeroTel), archivo);
        }
    }

    fclose(archivo);
}

// Elimina a un prestador de la LSO listaPrestadores.
void bajaLSO(LSO *listaPrestadores, int dnibaja, int *exito)
{
    int posicion = 0, aux;

    if ((*(listaPrestadores)).ultimo == 0)
    {
        *exito = 0;
    }
    else
    {
        localizar((*(listaPrestadores)).prestadores, dnibaja, exito, &posicion);
        if (*exito)
        {
            // Se encontró a la persona, preguntar si se desea continuar
            do
            {
                system("cls");
                printf("¿Esta seguro que desea dar de baja a la siguiente persona?:\n");
                printf("____________________________________________________\n");
                printf("Nombre del prestador: %s\n", (*(listaPrestadores)).prestadores[posicion].nombre);
                printf("Servicios del prestador: %s\n", (*(listaPrestadores)).prestadores[posicion].servicios);
                printf("Domicilio del prestador: %s\n", (*(listaPrestadores)).prestadores[posicion].domicilio);
                printf("Mail del prestador: %s\n", (*(listaPrestadores)).prestadores[posicion].mail);
                printf("Numero de telefono del prestador: %s\n",
                       (*(listaPrestadores)).prestadores[posicion].numeroTel);
                printf("____________________________________________________\n");
                printf("\n\n[1] Si\n[2] No\n");
                scanf("%d", &aux);
                getchar();
            } while (aux != 1 && aux != 2);

            if (aux == 1)
            {
                for (int i = posicion; i < (*(listaPrestadores)).ultimo; i++)
                {
                    (*(listaPrestadores)).prestadores[i] = (*(listaPrestadores)).prestadores[i + 1];
                }

                (*(listaPrestadores)).ultimo--;
                *exito = 1;
            }
            else
            {
                *exito = 2;
            }
        }
        else
        {
            *exito = 3;
        }
    }
}

// Muestra toda la estructura en paginas de 11 elementos.
void mostrar_estructuraLSO(LSO listaPrestadores)
{
    int i = 0, j = 0, limite;
    int pagina_actual = 0;
    int elementos_por_pagina = 11; // número de elementos por página

    while (j < listaPrestadores.ultimo)
    {
        printf("----------------------------------------------------\n");
        printf("               Pagina numero %d de %d               \n", pagina_actual + 1, (listaPrestadores.ultimo + elementos_por_pagina - 1) / elementos_por_pagina);
        printf("----------------------------------------------------\n");

        limite = j + elementos_por_pagina;
        if (limite > listaPrestadores.ultimo)
        {
            limite = listaPrestadores.ultimo;
        }

        for (i = j; i < limite; i++)
        {
            printf("----------------------------------------------------\n");
            printf("Elemento numero %d de la estructura.\n", i + 1);
            printf("----------------------------------------------------\n");
            printf("Dni de prestador: %d\n", listaPrestadores.prestadores[i].dni);
            printf("Nombre de prestador: %s\n", listaPrestadores.prestadores[i].nombre);
            printf("Servicios de prestador: %s\n", listaPrestadores.prestadores[i].servicios);
            printf("Domicilio de prestador: %s\n", listaPrestadores.prestadores[i].domicilio);
            printf("Mail de prestador: %s\n", listaPrestadores.prestadores[i].mail);
            printf("Numero de telefono de prestador: %s\n", listaPrestadores.prestadores[i].numeroTel);
            printf("____________________________________________________\n");
        }

        printf("ENTER para continuar.\n");
        getchar();

        j = limite;
        pagina_actual++;
    }
}

#endif // UNI_LSO_H
