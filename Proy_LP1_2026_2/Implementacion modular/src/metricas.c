#include <stddef.h>
#include "metricas.h"

MetricasRuta calcular_metricas_ruta(const Grafo *g, const ResultadoRuta *ruta) {
    MetricasRuta m = {0.0, 0.0, 0};
    if (!g || !ruta || !ruta->alcanzable || ruta->longitud_ruta <= 0) {
        return m;
    }

    m.num_saltos = ruta->longitud_ruta - 1;
    for (int i = 0; i < ruta->longitud_ruta - 1; i++) {
        int u = ruta->ruta[i];
        int v = ruta->ruta[i + 1];
        Enlace *e = obtener_enlace(g, u, v);
        if (e != NULL) {
            m.costo_total += e->costo;
            m.latencia_total += e->latencia;
        }
    }

    return m;
}

int obtener_nodos_aislados(const Grafo *g, int indices_aislados[MAX_NODOS]) {
    if (!g || !indices_aislados) return 0;

    int tiene_entrada_activa[MAX_NODOS] = {0};
    for (int u = 0; u < g->num_nodos; u++) {
        Enlace *e = g->nodos[u].lista;
        while (e != NULL) {
            if (e->activo == 1 && e->destino >= 0 && e->destino < g->num_nodos) {
                tiene_entrada_activa[e->destino] = 1;
            }
            e = e->sig;
        }
    }

    int total_aislados = 0;
    for (int i = 0; i < g->num_nodos; i++) {
        int tiene_salida_activa = 0;
        Enlace *e = g->nodos[i].lista;
        while (e != NULL) {
            if (e->activo == 1) {
                tiene_salida_activa = 1;
                break;
            }
            e = e->sig;
        }

        if (!tiene_salida_activa && !tiene_entrada_activa[i]) {
            indices_aislados[total_aislados++] = i;
        }
    }

    return total_aislados;
}