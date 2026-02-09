#ifndef ABB_H_INCLUDED

#define ABB_H_INCLUDED

#endif // ABB_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef struct
{
    int dni;
    char nombre[80];
    char servicios[120];
    char domicilio[80];
    char mail[50];
    char numeroTel[30];
} prestador;

typedef struct nodo
{
    prestador vipd;
    struct nodo *hijoIzquierdo;
    struct nodo *hijoDerecho;
} nodoABB;

typedef struct
{
    nodoABB *raiz;
    nodoABB *pos;
    nodoABB *padre;

} ABB;

void initABB(ABB *ABB)
{
    ABB->padre = NULL;
    ABB->raiz = NULL;
    ABB->pos = NULL;
}

void resetABB(ABB *ABB)
{
    ABB->padre = NULL;
    ABB->pos = NULL;
}

int localizarABB(int doc, ABB *ABB)
{
    nodoABB *auxpos, *ant;
    auxpos = ABB->raiz;
    ant = ABB->raiz;

    while (auxpos != NULL && doc != auxpos->vipd.dni)
    {
        ant = auxpos;
        if (doc > auxpos->vipd.dni)
        {
            auxpos = auxpos->hijoDerecho;
        }
        else
        {
            auxpos = auxpos->hijoIzquierdo;
        }
    }
    ABB->padre = ant;
    ABB->pos = auxpos;
    if (auxpos == NULL)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}

int altaABB(ABB *ABB, prestador nuevoPres)
{
    nodoABB *nodoAux;
    if (ABB->raiz == NULL)
    {
        nodoAux = malloc(sizeof(nodoABB));
        if (nodoAux == NULL)
        {
            return 2;
        }
        nodoAux->hijoIzquierdo = NULL;
        nodoAux->hijoDerecho = NULL;
        nodoAux->vipd = nuevoPres;
        ABB->raiz = nodoAux;
        return 1;
    }
    else if (localizarABB(nuevoPres.dni, ABB) == 0)
    {
        nodoAux = malloc(sizeof(nodoABB));
        if (nodoAux == NULL)
        {
            return 2;
        }

        nodoAux->hijoIzquierdo = NULL;
        nodoAux->hijoDerecho = NULL;
        nodoAux->vipd = nuevoPres;

        if (nuevoPres.dni > ABB->padre->vipd.dni)
        {
            ABB->padre->hijoDerecho = nodoAux;
        }
        else
        {

            ABB->padre->hijoIzquierdo = nodoAux;
        }
        return 1;
    }
    else
    {
        return 0;
    }
}

int bajaABB(ABB *ABB, unsigned long doc)
{
    int op;
    if (localizarABB(doc, ABB) == 0)
    {
        return 0;
    } // confirmar
    else
    {

        system("cls");
        printf("Â¿Esta seguro que desea dar de baja a la siguiente persona?:\n");
        printf("____________________________________________________\n");
        printf("Nombre del prestador: %s\n", ABB->pos->vipd.nombre);
        printf("Servicios del prestador: %s\n", ABB->pos->vipd.servicios);
        printf("Domicilio del prestador: %s\n", ABB->pos->vipd.domicilio);
        printf("Mail del prestador: %s\n", ABB->pos->vipd.mail);
        printf("Numero de telefono del prestador: %s\n", ABB->pos->vipd.numeroTel);
        printf("____________________________________________________\n");
        printf("Desea eliminar este prestador? 1=SI, 2=NO \n");
        scanf("%d", &op);

        if (op == 1)
        {
            if (ABB->pos->hijoDerecho != NULL)
            {
                if (ABB->pos->hijoIzquierdo != NULL)
                {

                    // Caso con dos hijos
                    nodoABB *auxpos = ABB->pos->hijoDerecho;
                    nodoABB *auxposp = ABB->pos;

                    while (auxpos->hijoIzquierdo != NULL)
                    {
                        auxposp = auxpos;
                        auxpos = auxpos->hijoIzquierdo;
                    }
                    ABB->pos->vipd = auxpos->vipd;
                    if (auxpos == auxposp)
                    {
                        ABB->pos->hijoDerecho = auxpos->hijoDerecho;
                    }
                    else
                    {
                        auxposp->hijoIzquierdo = auxpos->hijoDerecho;
                    }
                    free(auxpos);
                    return 1;
                }
                else
                {

                    // Caso con un hijoDerecho != NULL, hijoIzquierdo NULL
                    if (ABB->pos == ABB->raiz)
                    {
                        ABB->raiz = ABB->raiz->hijoDerecho;
                    }
                    else if (ABB->pos == ABB->padre->hijoIzquierdo)
                    {
                        ABB->padre->hijoIzquierdo = ABB->pos->hijoDerecho;
                    }
                    else
                    {
                        ABB->padre->hijoDerecho = ABB->pos->hijoDerecho;
                    }
                    free(ABB->pos);
                    return 1;
                }

                // caso con hijoIzquierdo!=NULL hijoDerecho NULL
            }
            else
            {
                if (ABB->raiz == ABB->pos)
                {
                    ABB->raiz = ABB->raiz->hijoIzquierdo;
                }
                else
                {
                    if (ABB->pos == ABB->padre->hijoIzquierdo)
                    {
                        ABB->padre->hijoIzquierdo = ABB->pos->hijoIzquierdo;
                    }
                    else
                    {
                        ABB->padre->hijoDerecho = ABB->pos->hijoIzquierdo;
                    }
                    free(ABB->pos);
                }

                return 1;
            }
        }
        else
        {
            return 2;
        }
    }
}

prestador evocacionABB(ABB *ABB, unsigned long x, int *auxres)
{
    prestador auxprestador;
    auxprestador.dni = MAS_INF;

    *auxres = localizarABB(x, ABB);

    if (*auxres == 1)
    {
        return ABB->pos->vipd;
    }
    else
        return auxprestador;
}

void preordenABB(nodoABB* nodo, int *i)
{
    if (nodo == NULL)
    {
    }
    else
    {
        printf("____________________________________________________\n");
        printf("Nodo: %d\n", *i);
        printf("____________________________________________________\n");
        printf("Nombre del prestador: %s\n", nodo->vipd.nombre);
        printf("Servicios del prestador: %s\n", nodo->vipd.servicios);
        printf("Domicilio del prestador: %s\n", nodo->vipd.domicilio);
        printf("Mail del prestador: %s\n", nodo->vipd.mail);
        printf("Numero de telefono del prestador: %s\n", nodo->vipd.numeroTel);
        printf("____________________________________________________\n");

        (*i)++;
        if (nodo->hijoIzquierdo != NULL)
        {
            printf("\nDNI hijo izquierdo: %d\n", nodo->hijoIzquierdo->vipd.dni);
        }
        else
        {
            printf("\nEl nodo no tiene hijo izquierdo. \n");
        }
        if (nodo->hijoDerecho != NULL)
        {
            printf("\nDNI hijo derecho: %d\n", nodo->hijoDerecho->vipd.dni);
        }
        else
        {
            printf("\nEl nodo no tiene hijo derecho.\n");
        }

        while(getchar() != '\n');
        printf("Presione ENTER para continuar");
        getchar();


        preordenABB(nodo->hijoIzquierdo, i);
        preordenABB(nodo->hijoDerecho, i);
    }
}