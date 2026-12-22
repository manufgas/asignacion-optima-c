# Asignación óptima en C

Asigna N actividades a N creadores maximizando el beneficio total.
Compara vuelta atrás con ramificación y poda.
Práctica de Algoritmos

Las tablas están prehechas sacadas de los ejemplos que dio la profesora.

Posteriormente todo se profundiza en el informe.

## Compilar y ejecutar

```bash
gcc -o ejecutable *.c -DN=7   # o -DN=3
./ejecutable
```

## Resultados (nodos)

| N | Vuelta atrás | Poda trivial | Poda precisa |
|---|---|---|---|
| 3 | 15 | 9 | 6 |
| 7 | 13699 | 6142 | 322 |

Más detalles en [Informe.pdf](Informe.pdf).
