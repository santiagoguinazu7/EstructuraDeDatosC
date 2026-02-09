/*
    Trabajo practico de maquina Nº2
    Estructuras de datos y algoritmos.

    P2 - GRUPO 09

    Integrantes:
        -Martini, Santiago.
        -Guiñazu, Santiago.
*/

#include "LSOB.h"

int main()
{

    LSO listaPrestadores;
    LSOB listaPrestadoresBinaria;
    ABB arbolPrestadores;

    int exito = 0, op = 0, i = 0;

    // Llamamos a todas las inicializaciones antes de comenzar.
    initLSO(&listaPrestadores);
    initABB(&arbolPrestadores);
    initLSOB(&listaPrestadoresBinaria);

    // Menu de opciones.
    while (op < 5)
    {

        system("cls");
        printf("-----------------------------------\n");
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("1. Mostrar Estructura LSO (Lista Secuencial Ordenada)\n");
        printf("2. Mostrar Estructura LSOBB (Lista Secuencial Ordenada con Búsqueda Binaria Triseccionada)\n");
        printf("3. Mostrar Estructura ABB (Árbol Binario de Búsqueda)\n");
        printf("0. Salir\n");
        printf("==========================\n");
        printf("Seleccione una opción: ");

        fflush(stdin);
        scanf("%d", &op);
        fflush(stdin);

        // Control del valor de opcion.
        if (op < 1 || op > 4)
        {
            op = 0;
            system("cls");
            printf("-----------------------------------\n");
            printf("    Ingrese una opcion valida.     \n");
            printf("-----------------------------------\n");
            Sleep(500);
        }

        switch (op)
        {
            case (1): {
                if (listaPrestadores.ultimo == 0) {
                    printf("--------------------------\n");
                    printf("La estructura esta vacia.\n");
                    printf("--------------------------\n");
                    Sleep(250);
                    break;
                } else {
                    printf("\n--- Mostrando estructura LSO ---\n");
                    mostrar_estructuraLSO(listaPrestadores);
                    break;
                }
            }

            case (2):
            {
                if (listaPrestadoresBinaria.contador == 0)
                {
                    printf("--------------------------\n");
                    printf("La estructura esta vacia.\n");
                    printf("--------------------------\n");
                    Sleep(250);
                    break;
                }
                else
                    mostrar_estructuraLSOB(listaPrestadoresBinaria);
                break;
            }
            case (3):
            {
                if (listaPrestadores.ultimo == 0)
                {
                    printf("--------------------------\n");
                    printf("La estructura esta vacia.\n");
                    printf("--------------------------\n");
                    Sleep(250);
                    break;
                }
                else
                      preordenABB(arbolPrestadores.raiz, &i);
                      break;
            }
         
        }
    }

    return 0;
}
