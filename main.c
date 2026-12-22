#include <stdio.h>
#include <string.h>
#include "voltaAtras.h"
#include "ramificacionPoda.h"

// Compilar con -DN=3 o -DN=7
//gcc -o ejecutable *.c -DN=3
//gcc -o ejecutable *.c -DN=7

int main() {
#if N == 3
    int B[N][N] = {{11, 17, 8}, {9, 7, 6}, {13, 15, 16}};

#else
    int B[N][N] = {{11, 17, 8, 16, 20, 14, 9}, {9, 7, 6, 12, 15, 18, 18}, {13, 15, 16, 12, 16, 18, 19}, {21, 24, 28, 17, 26, 20, 22}, {10, 14, 12, 11, 15, 13, 16}, {12, 20, 19, 13, 22, 17, 20}, {7, 21, 13, 5, 34, 9, 11}};

#endif //esto hace que en funcion de compilar -DN=3 o -DN=7 se elija una matriz u otra

    int s[N], mejor, nNodos, i, usadas;
    #if N != 3 && N != 7
    #error "N debe ser 3 o 7"
    #endif

    printf("\t----------- Bienvenido (n = %d) ----------- \n", N);

    // ---------- VUELTA ATRAS ----------
    for (usadas = 0; usadas <= 1; usadas++) {
        memset(s, -1, sizeof(s)); //pasamos todos los elementos del vector a -1
        vueltaAtras(B, usadas, s, &mejor);

        printf("\nVuelta atras %s vector usadas\n", usadas ? "CON" : "SIN"); //imprime si es con o sin vector usadas
        printf("El beneficio maximo es: %d\n", mejor);
        printf("Las asignaciones son: ");
        for (i = 0; i < N; i++) printf("%d ", s[i] + 1);
        
        printf("\n");
        printf("Nodos: %d, Criterio: %d, Generar: %d, Solucion: %d\n", nodos, nCriterio, nGenerar, nSolucion);
        printf("Mas hermanos: %d, Retroceder: %d, Pasos criterio: %d\n-\n", nMasHermanos, nRetroceder, pasosCriterio);
    }

    printf("\n\n\t----------- RAMIFICACION Y PODA -----------\n");

    nNodos = 0;
    mejor = AsignacionTrivial(B, s, &nNodos);
    printf("\nEstimaciones triviales\n");
    printf("El beneficio maximo es: %d\n", mejor);
    printf("Las asignaciones son: ");
    for (i = 0; i < N; i++) {
        printf("%d ", s[i] + 1);
    }
    printf("\nNodos explorados: %d\n-\n", nNodos);

    nNodos = 0;
    mejor = AsignacionPrecisa(B, s, &nNodos);
    printf("\nEstimaciones precisas\n");
    printf("El beneficio maximo es: %d\n", mejor);
    printf("Las asignaciones son: ");
    for (i = 0; i < N; i++) printf("%d ", s[i] + 1);
    
    printf("\nNodos explorados: %d\n\n\n\n", nNodos);

    return 0;
}