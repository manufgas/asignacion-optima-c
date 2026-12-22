#ifndef VOLTA_ATRAS_H
#define VOLTA_ATRAS_H



#ifndef N
#define N 3
#endif

typedef struct {
int n; //opcional, número de nodo
int tupla[N]; //solución parcial del nodo
int nivel; //nivel del nodo
int bact; //beneficio actual
int usadas[N]; //vector de actividades asignadas (valores 0 o 1)
float CI, BE, CS; //cota inferior, beneficio estimado, cota superior
}TIPOELEMENTONODO;
typedef TIPOELEMENTONODO NODO;

typedef NODO *PNODO;

extern int nodos, nCriterio, nGenerar, nSolucion, nMasHermanos, nRetroceder, pasosCriterio;


void GenerarNodo(PNODO nodo);

int CriterioUsadas(PNODO nodo);

int Solucion(PNODO nodo);

int MasHermanos(PNODO nodo);

void Retroceder(PNODO nodo, int B[][N], int usadas);

void Avanzar(PNODO nodo, int B[][N], int usadas);

int CriterioSinUsadas(PNODO nodo);

void vueltaAtras(int B[][N], int usadas, int s[], int *mejor);


#endif