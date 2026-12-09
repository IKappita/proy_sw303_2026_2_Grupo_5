#include <stdio.h>
#include "visualizacion.h"
void mostrar_listas_adyacencia(const Grafo *g) {
    if (!g) return;
    printf("\n=== LISTAS DE ADYACENCIA (%d nodos, %d enlaces) ===\n", g->num_nodos, g->num_enlaces);
    for (int i = 0; i < g->num_nodos; i++) {
        printf("[%d] Nodo %c: ", i, g->nodos[i].nombre);
        Enlace *e = g->nodos[i].lista;
        if (!e) {
            printf("(sin enlaces salientes)\n");
            continue;
        }
        while (e != NULL) {
            char des_char = g->nodos[e->destino].nombre;
            const char *estado = (e->activo == 1) ? "ACTIVO" : "CAIDO";
            printf("-> %c [costo: %.2f, lat: %.2f, %s] ", des_char, e->costo, e->latencia, estado);
            e = e->sig;
        }
        printf("\n");
    }
}

void mostrar_visualizacion_ascii(const Grafo *g) {
    if (!g) return;
    printf("\n================ ESQUEMA ASCII DE LA TOPOLOGIA ================\n");
    for (int i = 0; i < g->num_nodos; i++) {
        Enlace *e = g->nodos[i].lista;
        if (!e) {
            printf("  (%c)  (sin conexiones salientes)\n", g->nodos[i].nombre);
        } else {
            while (e != NULL) {
                const char *tag = (e->activo == 1) ? "ACT" : "OFF";
                printf("  (%c) -----[ C:%.2f | L:%.2f | %s ]-----> (%c)\n",
                       g->nodos[i].nombre,
                       e->costo,
                       e->latencia,
                       tag,
                       g->nodos[e->destino].nombre);
                e = e->sig;
            }
        }
    }
    printf("===============================================================\n");
}

void mostrar_nodos_aislados(const Grafo *g) {
    if (!g) return;
    int aislados[MAX_NODOS];
    int cant = obtener_nodos_aislados(g, aislados);

    printf("\n--- Diagnostico de Nodos Aislados ---\n");
    if (cant == 0) {
        printf("No se detectaron nodos aislados en la red.\n");
    } else {
        printf("Nodos aislados (%d): ", cant);
        for (int i = 0; i < cant; i++) {
            printf("%c%s", g->nodos[aislados[i]].nombre, (i < cant - 1) ? ", " : "\n");
        }
    }
}

static void imprimir_camino(const Grafo *g, const ResultadoRuta *res, const MetricasRuta *m, CriterioRuta criterio) {
    if (!res->alcanzable) {
        printf("Destino inalcanzable.\n");
        return;
    }
    printf("Ruta (%s): ", (criterio == CRITERIO_COSTO) ? "Costo" : "Latencia");
    for (int i = 0; i < res->longitud_ruta; i++) {
        printf("%c%s", g->nodos[res->ruta[i]].nombre, (i < res->longitud_ruta - 1) ? " -> " : "\n");
    }
    printf("Saltos: %d | Costo total: %.2f | Latencia total: %.2f\n",
           m->num_saltos, m->costo_total, m->latencia_total);
}

void mostrar_resultado_ruta(const Grafo *g, int origen, int destino, CriterioRuta criterio, const ResultadoRuta *res, const MetricasRuta *m) {
    if (!g || !res || !m) return;
    printf("\n--- Resultado de Ruta: %c -> %c ---\n", g->nodos[origen].nombre, g->nodos[destino].nombre);
    imprimir_camino(g, res, m, criterio);
}

void mostrar_reporte_falla(const Grafo *g, const ReporteFalla *rep) {
    if (!g || !rep) return;
    printf("\n--- Simulación de Falla en Enlace %c -> %c ---\n",
           g->nodos[rep->origen].nombre, g->nodos[rep->destino].nombre);

    if (rep->estado == ESTADO_FALLA_NODO_INVALIDO) {
        printf("Error: nodo de origen o destino invalido.\n");
        return;
    }
    if (rep->estado == ESTADO_FALLA_ENLACE_INEXISTENTE) {
        printf("Error: el enlace dirigido %c -> %c no existe.\n",
               g->nodos[rep->origen].nombre, g->nodos[rep->destino].nombre);
        return;
    }
    if (rep->estado == ESTADO_FALLA_YA_CAIDO) {
        printf("Aviso: el enlace %c -> %c ya se encuentra caido (activo = 0).\n",
               g->nodos[rep->origen].nombre, g->nodos[rep->destino].nombre);
        return;
    }

    printf("[ANTES DE LA FALLA] ");
    imprimir_camino(g, &rep->ruta_antes, &rep->metricas_antes, rep->criterio);

    printf("[DESPUES DE LA FALLA] ");
    imprimir_camino(g, &rep->ruta_despues, &rep->metricas_despues, rep->criterio);

    if (rep->ruta_antes.alcanzable && rep->ruta_despues.alcanzable) {
        double diff_costo = rep->metricas_despues.costo_total - rep->metricas_antes.costo_total;
        double diff_lat = rep->metricas_despues.latencia_total - rep->metricas_antes.latencia_total;
        printf("Variacion -> Costo: %+.2f | Latencia: %+.2f\n", diff_costo, diff_lat);
    }
}