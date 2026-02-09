#ifndef LSOB_H_INCLUDED
#define LSOB_H_INCLUDED
#endif // LSOB_H_INCLUDED

#include "LSO.h"

#define MAXLSO 111

typedef struct
{
    prestador list[MAXLSO - 1];
    int contador;
    float eExMax, eExMed, eFrMax, eFrMed, aMax, aMed, bMax, bMed, auxCont;
    int eExCant, eFrCant, aCant, bCant;
    int auxarr[MAXLSO];
} LSOB;

void initLSOB(LSOB *lista)
{
    int i;
    for (i = 0; i < MAXLSO - 1; ++i)
    {
        lista->list[i].dni = 0;
    }
    lista->contador = 0;
    lista->eExMax = 0;
    lista->aMax = 0;
    lista->bMax = 0;
    lista->eFrMax = 0;
    lista->bMed = 0;
    lista->bCant = 0;
    lista->eFrMed = 0;
    lista->eExCant = 0;
    lista->eFrCant = 0;
    lista->aCant = 0;
    lista->aMed = 0;
    lista->eExMed = 0;
}

int localizarLSOTri(LSOB *lista, int doc, int *pos,float *costo)
{
    *costo=0;
    lista->auxCont = 0;
    if (lista->contador != 0)
    {
        int li = 0;
        int ls = lista->contador;  // Limite superior exclusivo

        while (li < ls)
        {
            // Calcular los puntos de trisección
            int tercio1 = li + (ls - li) / 3; // Un tercio desde el inicio
            int tercio2 = li + 2 * (ls - li) / 3; // Dos tercios desde el inicio
            (*costo)++;
            lista->auxCont++;  // Contar la comparación en tercio1
            if (doc == lista->list[tercio1].dni)
            {

                *pos = tercio1;
                return 1;  // Dato encontrado
            }
            (*costo)++;
            lista->auxCont++;  // Contar la comparación en tercio2
            if (doc == lista->list[tercio2].dni)
            {

                *pos = tercio2;
                return 1;  // Dato encontrado
            }

            // Si x es menor que el valor en tercio1, buscar en el primer tercio
            if (doc < lista->list[tercio1].dni)
            {
                costo+=1;
                ls = tercio1;  // Limite superior exclusivo
            }
                // Si x está entre tercio1 y tercio2, buscar en el segundo tercio
            else if (doc < lista->list[tercio2].dni)
            {
                costo+=1;
                li = tercio1 + 1;
                ls = tercio2;
                // Limite superior exclusivo
            }
                // Si x es mayor que tercio2, buscar en el tercer tercio
            else
            {
                costo+=1;
                li = tercio2 + 1;
            }
        }

        // Si no se encuentra, se determina la posición donde debería ir
        *pos = li;
        return 0;  // Dato no encontrado
    }
    else
    {
        *pos = 0;
        return 0;  // Lista vacía
    }
}



int altaLSOB(LSOB *lista, prestador nuevoPres,float *costo)
{
    int pos;
    float costoBusqueda = 0;
    if (localizarLSOTri(lista, nuevoPres.dni, &pos,&costoBusqueda) == 1)
    {
        return 0;
    }
    else
    {
        lista->auxCont = 0;
        int i;
        float costoDesplazamiento = 0;
        for (i = lista->contador; i > pos; i--)
        {
            lista->list[i] = lista->list[i - 1];
            lista->auxCont += 1.5;
            costoDesplazamiento += 1;
        }
        lista->list[pos] = nuevoPres;
        lista->aMed += lista->auxCont;
        lista->contador++;
        lista->aCant++;
        if (lista->auxCont > lista->aMax)
        {
            lista->aMax = lista->auxCont;
        }
        *costo = costoBusqueda + costoDesplazamiento;
        return 1;
    }
}

int bajaLSOB(LSOB *lista, prestador x,float *costo)
{
    float costobusqueda=0,costodesplazamiento=0;

    int pos, op, i;
    if (localizarLSOTri(lista, x.dni, &pos,&costobusqueda) == 0 || strcmp(lista->list[pos].nombre, x.nombre) != 0 ||
        (strcmp(lista->list[pos].numeroTel, x.numeroTel) != 0) ||
        !strcmp(lista->list[pos].servicios, x.servicios) || !strcmp(lista->list[pos].domicilio, x.domicilio) ||
        strcmp(lista->list[pos].nombre, x.nombre) != 0)
    {
        return 0;
    }
    else
    {
        lista->auxCont = 0;
        i = pos;

        while (i < lista->contador - 1)
        {
            lista->list[i] = lista->list[i + 1];
            i++;
            lista->auxCont += 1.5;
            costodesplazamiento+=1;
        }
        lista->contador--;
        lista->bMed += lista->auxCont;
        lista->bCant++;
        if (lista->auxCont > lista->bMax)
        {
            lista->bMax = lista->auxCont;
        }
    }
    *costo=costobusqueda + costodesplazamiento;
}

prestador evocacionLSOB(LSOB *lista, int doc, int *res,float *costo)
{
    float costobusqueda=0;
    int pos;
    prestador presAux;
    presAux.dni = MAS_INF;
    if (localizarLSOTri(lista, doc, &pos,&costobusqueda) == 1)
    {
        *res = 1;
        lista->eExMed += lista->auxCont;
        lista->eExCant++;
        if (lista->auxCont > lista->eExMax)
        {
            lista->eExMax = lista->auxCont;
        }
        *costo = costobusqueda;
        return lista->list[pos];
    }
    else
    {
        *res = 0;
        lista->eFrMed += lista->auxCont;
        lista->eFrCant++;
        if (lista->auxCont > lista->eFrMax)
        {
            lista->eFrMax = lista->auxCont;
        }
        *costo = costobusqueda;
        return presAux;
    }
}

void mostrar_estructuraLSOB(LSOB listaPrestadores)
{
    int i = 0, j = 0, limite;
    int pagina_actual = 0;
    int elementos_por_pagina = 11;

    while (j < listaPrestadores.contador)
    {
        printf("----------------------------------------------------\n");
        printf("               Pagina numero %d de %d               \n", pagina_actual + 1, (listaPrestadores.contador + elementos_por_pagina - 1) / elementos_por_pagina);
        printf("----------------------------------------------------\n");

        limite = j + elementos_por_pagina;
        if (limite > listaPrestadores.contador)
        {
            limite = listaPrestadores.contador;
        }

        for (i = j; i < limite; i++)
        {
            printf("----------------------------------------------------\n");
            printf("Elemento numero %d de la estructura.\n", i + 1);
            printf("----------------------------------------------------\n");
            printf("Dni de prestador: %d\n", listaPrestadores.list[i].dni);
            printf("Nombre de prestador: %s\n", listaPrestadores.list[i].nombre);
            printf("Servicios de prestador: %s\n", listaPrestadores.list[i].servicios);
            printf("Domicilio de prestador: %s\n", listaPrestadores.list[i].domicilio);
            printf("Mail de prestador: %s\n", listaPrestadores.list[i].mail);
            printf("Numero de telefono de prestador: %s\n", listaPrestadores.list[i].numeroTel);
            printf("____________________________________________________\n");
        }

        printf("ENTER para continuar.\n");
        getchar();

        j = limite;
        pagina_actual++;
    }
}
