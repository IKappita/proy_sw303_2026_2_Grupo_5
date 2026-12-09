#include "fallas.h"

ReporteFalla simular_caida_enlace(Grafo *g, int origen, int destino, int eval_origen, int eval_destino, CriterioRuta criterio) {
    ReporteFalla rep;
    rep.estado = ESTADO_FALLA_OK;
    rep.origen = origen;
    rep.destino = destino;
    rep.criterio = criterio;

    if (!g || origen < 0 || origen >= g->num_nodos || destino < 0 || destino >= g->num_nodos) {
        rep.estado = ESTADO_FALLA_NODO_INVALIDO;
        return rep;
    }

    Enlace *e = obtener_enlace(g, origen, destino);
    if (!e) {
        rep.estado = ESTADO_FALLA_ENLACE_INEXISTENTE;
        return rep;
    }

    if (e->activo == 0) {
        rep.estado = ESTADO_FALLA_YA_CAIDO;
        return rep;
    }

    // Ruta y metricas antes de la falla
    rep.ruta_antes = calcular_ruta_dijkstra(g, eval_origen, eval_destino, criterio);
    rep.metricas_antes = calcular_metricas_ruta(g, &rep.ruta_antes);

    // Desactivar enlace sin liberar memoria
    e->activo = 0;

    // Ruta y metricas despues de la falla
    rep.ruta_despues = calcular_ruta_dijkstra(g, eval_origen, eval_destino, criterio);
    rep.metricas_despues = calcular_metricas_ruta(g, &rep.ruta_despues);

    return rep;
}

EstadoOperacionFalla restaurar_enlace(Grafo *g, int origen, int destino) {
    if (!g || origen < 0 || origen >= g->num_nodos || destino < 0 || destino >= g->num_nodos) {
        return ESTADO_FALLA_NODO_INVALIDO;
    }

    Enlace *e = obtener_enlace(g, origen, destino);
    if (!e) {
        return ESTADO_FALLA_ENLACE_INEXISTENTE;
    }

    if (e->activo == 1) {
        return ESTADO_FALLA_YA_ACTIVO;
    }

    e->activo = 1;
    return ESTADO_FALLA_OK;
}