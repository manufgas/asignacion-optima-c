#include "ramificacionPoda.h"
#include "lista.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
int verboseRP = 0;
 
 
void BE(NODO *x){ 
    x->BE = (x->CI + x->CS) / 2.0f;

}
 
void CI_trivial(NODO *x) { 
    x->CI = (float)x->bact; 
}
void CS_trivial(NODO *x, int maxB) {
    x->CS = (float)(x->bact + (N - 1 - x->nivel) * maxB);
}
 

int _AsignacionVoraz(NODO x, int B[][N]) {

    int i, j, bmax, tmax, total = x.bact;

    for (i = x.nivel + 1; i < N; i++) {
        bmax = -1; tmax = -1;
        for (j = 0; j < N; j++)
            if (!x.usadas[j] && B[i][j] > bmax) { bmax = B[i][j]; tmax = j; }
        x.usadas[tmax] = 1;
        total += bmax;
    }
    return total;
}
 

int _MaximosActividades(NODO x, int B[][N]) {
    int i, j, m, total = x.bact;
    for (j = 0; j < N; j++) {
        if (x.usadas[j]) continue;
        m = -1;
        for (i = x.nivel + 1; i < N; i++)
            if (B[i][j] > m) m = B[i][j];
        total += m;
    }
    return total;
}
 
void CI_precisa(NODO *x, int B[][N]) { x->CI = (float)_AsignacionVoraz(*x, B); }
void CS_precisa(NODO *x, int B[][N]) { x->CS = (float)_MaximosActividades(*x, B); }
 
// Completa la tupla con la asignacion voraz (se usa cuando CI == CS)
NODO _SolAsignacionVoraz(NODO x, int B[][N]) {
    int i, j, bmax, tmax;
    for (i = x.nivel + 1; i < N; i++) {
        bmax = -1; tmax = -1;
        for (j = 0; j < N; j++)
            if (!x.usadas[j] && B[i][j] > bmax) { bmax = B[i][j]; tmax = j; }
        x.tupla[i] = tmax;
        x.usadas[tmax] = 1;
        x.bact += bmax;
    }
    x.nivel = N - 1;
    return x;
}
 

 
int SolucionRP(NODO x) { return x.nivel == N - 1; }
 

static NODO *almacen = NULL;
static int nAlmacen = 0, capAlmacen = 0;
 
static void insertarNodoLNV(TLISTA *LNV, NODO y) {
    TIPOELEMENTO e;
    if (nAlmacen == capAlmacen) {
        capAlmacen = capAlmacen ? 2 * capAlmacen : 256; //si tiene valor lo duplica, si no lo inicializa a 256 (no creo q aumentarlo igualmente)
        almacen = (NODO *)realloc(almacen, capAlmacen * sizeof(NODO));
    }
    almacen[nAlmacen] = y;
    memset(&e, 0, sizeof(e));
    snprintf(e.id, sizeof(e.id), "%d", nAlmacen++);
    insertarElementoLista(LNV, primeroLista(*LNV), e);// LIFO: por el principio
}
 

NODO Seleccionar(TLISTA *LNV) {
    TPOSICION p = primeroLista(*LNV), pmax = p;
    TIPOELEMENTO e;
    int idx, imax = -1;
    float max = -1e30f;
    while (p != finLista(*LNV)) {
        recuperarElementoLista(*LNV, p, &e);
        idx = atoi(e.id);
        if (almacen[idx].BE > max) { max = almacen[idx].BE; pmax = p; imax = idx; }
        p = siguienteLista(*LNV, p);
    }
    suprimirElementoLista(LNV, pmax);
    return almacen[imax];
}
 
static void calcularCotas(NODO *x, int B[][N], int precisa, int maxB) {
    if (precisa){ 
        CI_precisa(x, B); CS_precisa(x, B); 
    }
    else{ 
        CI_trivial(x);    CS_trivial(x, maxB);
    }
    BE(x);
}
 

 
static int ramificacionPoda(int B[][N], int s[], int *nNodos, int precisa) {
    TLISTA LNV;
    NODO raiz, x, y, sol;
    float C;
    int i, j, maxB = B[0][0], extraidos = 0;
 
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            if (B[i][j] > maxB) maxB = B[i][j]; //busca el maximo de la matriz
 
    *nNodos = 0;
    nAlmacen = 0;
    raiz.bact = 0;
    raiz.nivel = -1;
    for (i = 0; i < N; i++) { 
        raiz.tupla[i] = -1; 
        raiz.usadas[i] = 0; 
    }
    calcularCotas(&raiz, B, precisa, maxB);
    raiz.n = ++(*nNodos);
 
    sol = raiz;
    sol.bact = -1;
 
    C = raiz.CI;
    crearLista(&LNV);
    if (verboseRP)
        printf("Nodo %d: CI=%g BE=%.1f CS=%g -->entra en LNV\n", raiz.n, raiz.CI, raiz.BE, raiz.CS);
 
    if (precisa && raiz.CI == raiz.CS) {// solucion voraz directa
        sol = _SolAsignacionVoraz(raiz, B);
    } else {
        insertarNodoLNV(&LNV, raiz);
    }
 
    while (!esListaVacia(LNV)) {
        x = Seleccionar(&LNV);
        extraidos++;
        if (x.CS > C) {// ramifica
            if (verboseRP) printf("Ramifico nodo %d\n", x.n);
            for (i = 0; i < N; i++) {
                if (x.usadas[i]) continue;
                y = x;
                y.nivel = x.nivel + 1;
                y.tupla[y.nivel] = i;
                y.usadas[i] = 1;
                y.bact = x.bact + B[y.nivel][i];
                y.n = ++(*nNodos);
                calcularCotas(&y, B, precisa, maxB);
                if (verboseRP)
                    printf("Nodo %d: CI=%g BE=%.1f CS=%g -->", y.n, y.CI, y.BE, y.CS);
 
                if (precisa && !SolucionRP(y) && y.CS >= C && y.CS == y.CI) {
                    y = _SolAsignacionVoraz(y, B);
                    if (y.bact > sol.bact) {
                        sol = y;
                        if (sol.bact > C) C = (float)sol.bact;
                        if (verboseRP) printf("es solucion voraz\n");
                        continue;
                    }
                }
                if (SolucionRP(y) && y.bact > sol.bact) {
                    sol = y;
                    if (sol.bact > C) C = (float)sol.bact;
                    if (verboseRP) printf("es solucion\n");
                } else if (!SolucionRP(y) && y.CS > C) {
                    insertarNodoLNV(&LNV, y);
                    if (y.CI > C) C = y.CI;
                    if (verboseRP) printf("entra en LNV\n");
                } else if (verboseRP) printf("no entra en LNV\n");
            }
        } else if (precisa && x.CS == C && x.CS == x.CI) {
            NODO v = _SolAsignacionVoraz(x, B);   // x es solucion voraz
            if (v.bact > sol.bact) sol = v;
            if (verboseRP) printf("Nodo %d es solucion voraz\n", x.n);
        } else if (verboseRP) printf("Podo nodo %d\n", x.n);
    }
    if (verboseRP) printf("LNV VACIA\nNodos extraidos de la LNV: %d\n", extraidos);
 
    destruirLista(&LNV);
    free(almacen); almacen = NULL; nAlmacen = capAlmacen = 0;
    for (i = 0; i < N; i++) s[i] = sol.tupla[i];
    return sol.bact;
}
 
int AsignacionTrivial(int B[][N], int s[], int *nNodos) { 
    return ramificacionPoda(B, s, nNodos, 0); 
}
int AsignacionPrecisa(int B[][N], int s[], int *nNodos) { 
    return ramificacionPoda(B, s, nNodos, 1); 
}
 