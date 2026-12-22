#ifndef RAMIFICACION_PODA_H
#define RAMIFICACION_PODA_H
#include "voltaAtras.h"

int _AsignacionVoraz(NODO x, int B[][N]);
int _MaximosActividades(NODO x, int B[][N]);
int AsignacionTrivial(int B[][N], int s[], int *nNodos);
int AsignacionPrecisa(int B[][N], int s[], int *nNodos);



#endif