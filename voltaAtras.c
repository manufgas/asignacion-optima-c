#include "voltaAtras.h"
#include "lista.h"
#include <stdio.h>
#include <stdlib.h>



int nodos = 0, nCriterio = 0, nGenerar = 0, nSolucion = 0;
int nMasHermanos = 0, nRetroceder = 0, pasosCriterio = 0;


void GenerarNodo(PNODO nodo) {
    nodo->tupla[nodo->nivel]++;// siguiente actividad candidata
}

int CriterioUsadas(PNODO nodo){
    pasosCriterio++;
    return !nodo->usadas[nodo->tupla[nodo->nivel]];
}

int Solucion(PNODO nodo){ 
    return nodo->nivel == N - 1; 
}

int MasHermanos(PNODO nodo){ 
    return nodo->tupla[nodo->nivel] < N - 1;
}

void Retroceder(PNODO nodo, int B[][N], int usadas) {
    nodo->tupla[nodo->nivel] = -1;
    nodo->nivel--;
    if (nodo->nivel < 0) return;
    int i = nodo->nivel;
    int a = nodo->tupla[i];
    nodo->bact -= B[i][a];
    if(usadas == 1){
    nodo->usadas[a] = 0;
    }
}

void Avanzar(PNODO nodo, int B[][N], int usadas) {
    int i = nodo->nivel, a = nodo->tupla[i];
    nodo->bact += B[i][a];
    if(usadas == 1){
        nodo->usadas[a] = 1;
    }
    nodo->nivel++;
    nodo->tupla[nodo->nivel] = -1;
}

int CriterioSinUsadas(PNODO nodo) {
    int i;
    for (i = 0; i < nodo->nivel; i++) {
        pasosCriterio++;
        if (nodo->tupla[i] == nodo->tupla[nodo->nivel])
            return 0;
    }
    return 1;
}


void vueltaAtras(int B[][N], int usadas, int s[], int *mejor) {
    NODO nodo;
    int i, ok, avanzado, total;
 
    // Poner contadores a 0
    nodos = nCriterio = nGenerar = nSolucion = 0;
    nMasHermanos = nRetroceder = pasosCriterio = 0;
 
    // Nodo inicial
    nodo.nivel = 0;
    nodo.bact = 0;
    for (i = 0; i < N; i++) {
        nodo.tupla[i] = -1;
        nodo.usadas[i] = 0;
    }
    *mejor = -1;
 
    do {
        GenerarNodo(&nodo);
        nGenerar++;
 
        nCriterio++;
        ok = (usadas == 1) ? CriterioUsadas(&nodo) : CriterioSinUsadas(&nodo);
        avanzado = 0;
        if (ok) {
            nodos++;
            nSolucion++;
            if (Solucion(&nodo)) {
                // en el último nivel falta sumar el beneficio de esta asignación
                total = nodo.bact + B[nodo.nivel][nodo.tupla[nodo.nivel]];
                if (total > *mejor) {
                    *mejor = total;
                    for (i = 0; i < N; i++)
                        s[i] = nodo.tupla[i];
                }
            } else {
                Avanzar(&nodo, B, usadas);
                avanzado = 1;
            }
        }
 
        // Si no hemos avanzado: pasar al hermano o retroceder
        if (avanzado == 0) {
            while (nodo.nivel >= 0) {
                nMasHermanos++;
                if (MasHermanos(&nodo)) break;
                Retroceder(&nodo, B, usadas);
                nRetroceder++;
            }
        }
    } while (nodo.nivel != -1);
}