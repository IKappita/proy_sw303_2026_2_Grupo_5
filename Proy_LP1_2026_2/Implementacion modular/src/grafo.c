#include <stdio.h>
#include <stdlib.h>
#include "grafo.h"

void inicializar_grafo(Grafo *g) {
    if (!g) return;
    g->num_nodos = 0;
    g->num_enlaces = 0;
    for (int i = 0; i < MAX_NODOS; i++) {
        g->nodos[i].nombre = '\0';
        g->nodos[i].lista = NULL;
    }
}

int buscar_indice_nodo(const Grafo *g, char nombre) {
    if (!g) return -1;
    for (int i = 0; i < g->num_nodos; i++) {
        if (g->nodos[i].nombre == nombre) {
            return i;
        }
    }
    return -1;
}

int registrar_nodo(Grafo *g, char nombre) {
    if (!g || g->num_nodos >= MAX_NODOS) return -1;
    if (buscar_indice_nodo(g, nombre) != -1) return -1; // Duplicado

    int idx = g->num_nodos;
    g->nodos[idx].nombre = nombre;
    g->nodos[idx].lista = NULL;
    g->num_nodos++;
    return idx;
}

int existe_enlace(const Grafo *g, int origen, int destino) {
    if (!g || origen < 0 || origen >= g->num_nodos) return 0;
    Enlace *actual = g->nodos[origen].lista;
    while (actual != NULL) {
        if (actual->destino == destino) {
            return 1;
        }
        actual = actual->sig;
    }
    return 0;
}

int agregar_enlace(Grafo *g, int origen, int destino, double costo, double latencia) {
    if (!g) return 0;
    if (origen < 0 || origen >= g->num_nodos || destino < 0 || destino >= g->num_nodos) return 0;
    if (costo < 0.0 || latencia < 0.0) return 0;
    if (existe_enlace(g, origen, destino)) return 0; // Rechaza enlaces duplicados

    Enlace *nuevo = (Enlace *)malloc(sizeof(Enlace));
    if (!nuevo) {
        fprintf(stderr, "Error: no se pudo reservar memoria para un enlace.\n");
        return 0;
    }

    nuevo->destino = destino;
    nuevo->costo = costo;
    nuevo->latencia = latencia;
    nuevo->activo = 1;
    nuevo->sig = NULL;

    // Insertar al final para preservar el orden de lectura del archivo
    if (g->nodos[origen].lista == NULL) {
        g->nodos[origen].lista = nuevo;
    } else {
        Enlace *aux = g->nodos[origen].lista;
        while (aux->sig != NULL) {
            aux = aux->sig;
        }
        aux->sig = nuevo;
    }

    g->num_enlaces++;
    return 1;
}

Enlace* obtener_enlace(const Grafo *g, int origen, int destino) {
    if (!g || origen < 0 || origen >= g->num_nodos) return NULL;
    Enlace *actual = g->nodos[origen].lista;
    while (actual != NULL) {
        if (actual->destino == destino) {
            return actual;
        }
        actual = actual->sig;
    }
    return NULL;
}

void liberar_grafo(Grafo *g) {
    if (!g) return;
    for (int i = 0; i < MAX_NODOS; i++) {
        Enlace *actual = g->nodos[i].lista;
        while (actual != NULL) {
            Enlace *sig = actual->sig;
            free(actual);
            actual = sig;
        }
        g->nodos[i].lista = NULL;
        g->nodos[i].nombre = '\0';
    }
    g->num_nodos = 0;
    g->num_enlaces = 0;
}