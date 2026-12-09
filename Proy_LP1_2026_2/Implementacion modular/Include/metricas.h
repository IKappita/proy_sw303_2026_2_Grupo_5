#ifndef METRICAS_H
#define METRICAS_H

#include "grafo.h"
#include "algoritmo_rutas.h"

typedef struct {
    double costo_total;
    double latencia_total;
    int num_saltos;
} MetricasRuta;

MetricasRuta calcular_metricas_ruta(const Grafo *g, const ResultadoRuta *ruta);
int obtener_nodos_aislados(const Grafo *g, int indices_aislados[MAX_NODOS]);

#endif