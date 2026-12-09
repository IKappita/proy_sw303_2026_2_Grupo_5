#include <stddef.h>
#include "algoritmo_rutas.h"

ResultadoRuta calcular_ruta_dijkstra(const Grafo *g, int origen, int destino, CriterioRuta criterio) {
    ResultadoRuta res;
    res.alcanzable = 0;
    res.longitud_ruta = 0;
    res.peso_optimizado = INF_DIST;
    for (int i = 0; i < MAX_NODOS; i++) {
        res.ruta[i] = -1;
    }

    if (!g || g->num_nodos <= 0) return res;
    if (origen < 0 || origen >= g->num_nodos || destino < 0 || destino >= g->num_nodos) return res;

    double dist[MAX_NODOS];
    int visitado[MAX_NODOS];
    int padre[MAX_NODOS];

    for (int i = 0; i < g->num_nodos; i++) {
        dist[i] = INF_DIST;
        visitado[i] = 0;
        padre[i] = -1;
    }
    dist[origen] = 0.0;

    for (int iter = 0; iter < g->num_nodos; iter++) {
        int u = -1;
        double menor_dist = INF_DIST;

        for (int i = 0; i < g->num_nodos; i++) {
            if (!visitado[i] && dist[i] < menor_dist) {
                menor_dist = dist[i];
                u = i;
            }
        }

        if (u == -1) break;
        visitado[u] = 1;
        if (u == destino) break;

        Enlace *e = g->nodos[u].lista;
        while (e != NULL) {
            if (e->activo == 1 && !visitado[e->destino]) {
                double peso = (criterio == CRITERIO_COSTO) ? e->costo : e->latencia;
                if (dist[u] + peso < dist[e->destino]) {
                    dist[e->destino] = dist[u] + peso;
                    padre[e->destino] = u;
                }
            }
            e = e->sig;
        }
    }

    if (dist[destino] >= INF_DIST * 0.5) {
        return res;
    }

    // Reconstruir ruta mediante backtracking sobre padre[]
    int inversa[MAX_NODOS];
    int cant = 0;
    int actual = destino;
    while (actual != -1 && cant < MAX_NODOS) {
        inversa[cant++] = actual;
        if (actual == origen) break;
        actual = padre[actual];
    }

    if (cant == 0 || inversa[cant - 1] != origen) {
        return res;
    }

    for (int i = 0; i < cant; i++) {
        res.ruta[i] = inversa[cant - 1 - i];
    }
    res.longitud_ruta = cant;
    res.alcanzable = 1;
    res.peso_optimizado = dist[destino];

    return res;
}