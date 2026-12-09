#ifndef ALGORITMO_RUTAS_H
#define ALGORITMO_RUTAS_H

#include "grafo.h"

typedef enum {
    CRITERIO_COSTO = 0,
    CRITERIO_LATENCIA = 1
} CriterioRuta;

typedef struct {
    int alcanzable;
    int longitud_ruta;
    int ruta[MAX_NODOS];
    double peso_optimizado;
} ResultadoRuta;

ResultadoRuta calcular_ruta_dijkstra(const Grafo *g, int origen, int destino, CriterioRuta criterio);

#endif