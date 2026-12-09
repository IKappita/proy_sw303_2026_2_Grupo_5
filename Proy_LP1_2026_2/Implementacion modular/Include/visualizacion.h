#ifndef VISUALIZACION_H
#define VISUALIZACION_H

#include "grafo.h"
#include "algoritmo_rutas.h"
#include "metricas.h"
#include "fallas.h"

void mostrar_listas_adyacencia(const Grafo *g);
void mostrar_visualizacion_ascii(const Grafo *g);
void mostrar_nodos_aislados(const Grafo *g);
void mostrar_resultado_ruta(const Grafo *g, int origen, int destino, CriterioRuta criterio, const ResultadoRuta *res, const MetricasRuta *m);
void mostrar_reporte_falla(const Grafo *g, const ReporteFalla *rep);

#endif