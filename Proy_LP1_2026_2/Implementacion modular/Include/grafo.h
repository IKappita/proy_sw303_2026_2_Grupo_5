#ifndef GRAFO_H
#define GRAFO_H

#define MAX_NODOS 26
#define INF_DIST 1e18

typedef struct Enlace {
    int destino;
    double costo;
    double latencia;
    int activo; // 1: activo, 0: caido
    struct Enlace *sig;
} Enlace;

typedef struct Nodo {
    char nombre;
    Enlace *lista;
} Nodo;

typedef struct {
    Nodo nodos[MAX_NODOS];
    int num_nodos;
    int num_enlaces;
} Grafo;

void inicializar_grafo(Grafo *g);
int buscar_indice_nodo(const Grafo *g, char nombre);
int registrar_nodo(Grafo *g, char nombre);
int existe_enlace(const Grafo *g, int origen, int destino);
int agregar_enlace(Grafo *g, int origen, int destino, double costo, double latencia);
Enlace* obtener_enlace(const Grafo *g, int origen, int destino);
void liberar_grafo(Grafo *g);

#endif