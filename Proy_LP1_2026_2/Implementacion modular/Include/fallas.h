#ifndef FALLAS_H
#define FALLAS_H

#include "grafo.h"
#include "algoritmo_rutas.h"
#include "metricas.h"

typedef enum {
    ESTADO_FALLA_OK = 0,
    ESTADO_FALLA_NODO_INVALIDO = 1,
    ESTADO_FALLA_ENLACE_INEXISTENTE = 2,
    ESTADO_FALLA_YA_CAIDO = 3,
    ESTADO_FALLA_YA_ACTIVO = 4
} EstadoOperacionFalla;

typedef struct {
    EstadoOperacionFalla estado;
    int origen;
    int destino;
    CriterioRuta criterio;
    ResultadoRuta ruta_antes;
    MetricasRuta metricas_antes;
    ResultadoRuta ruta_despues;
    MetricasRuta metricas_despues;
} ReporteFalla;

ReporteFalla simular_caida_enlace(Grafo *g, int origen, int destino, int eval_origen, int eval_destino, CriterioRuta criterio);
EstadoOperacionFalla restaurar_enlace(Grafo *g, int origen, int destino);

#endif