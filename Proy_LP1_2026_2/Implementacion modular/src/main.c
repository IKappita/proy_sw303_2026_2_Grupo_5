#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "grafo.h"
#include "lector_topologia.h"
#include "algoritmo_rutas.h"
#include "metricas.h"
#include "fallas.h"
#include "visualizacion.h"

static void limpiar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static void limpiar_ruta(char *ruta) {
    if (!ruta) return;
    size_t len = strlen(ruta);
    while (len > 0 && (ruta[len - 1] == '\n' || ruta[len - 1] == '\r' ||
                       ruta[len - 1] == ' ' || ruta[len - 1] == '\t')) {
        ruta[--len] = '\0';
    }
    size_t inicio = 0;
    while (ruta[inicio] == ' ' || ruta[inicio] == '\t') {
        inicio++;
    }
    if (inicio > 0) {
        memmove(ruta, ruta + inicio, strlen(ruta + inicio) + 1);
        len = strlen(ruta);
    }
    if (len >= 2 && ruta[0] == '"' && ruta[len - 1] == '"') {
        ruta[len - 1] = '\0';
        memmove(ruta, ruta + 1, len - 1);
    }
}

static char leer_letra_nodo(const char *mensaje) {
    char buf[32];
    printf("%s", mensaje);
    if (scanf(" %31s", buf) != 1) {
        limpiar_buffer();
        return '\0';
    }
    return (char)toupper((unsigned char)buf[0]);
}

int main(void) {
    Grafo grafo;
    inicializar_grafo(&grafo);

    char archivo[256] = "topologia.txt";
    printf("Archivo de topologia (Enter para usar '%s'): ", archivo);

    char entrada_archivo[256];
    if (fgets(entrada_archivo, sizeof(entrada_archivo), stdin) != NULL) {
        limpiar_ruta(entrada_archivo);
        if (entrada_archivo[0] != '\0') {
            snprintf(archivo, sizeof(archivo), "%s", entrada_archivo);
        }
    }

    if (!cargar_topologia(archivo, &grafo)) {
        printf("No se pudo cargar la topologia. Saliendo...\n");
        liberar_grafo(&grafo);
        return 1;
    }

    printf("Red cargada correctamente (%d nodos, %d enlaces).\n", grafo.num_nodos, grafo.num_enlaces);

    int opcion = -1;
    do {
        printf("\n=== ANALIZADOR DE REDES Y RUTAS (SW303) ===\n");
        printf("1. Ver listas de adyacencia\n");
        printf("2. Ver esquema ASCII de la red\n");
        printf("3. Detectar nodos aislados\n");
        printf("4. Calcular ruta optima (Costo o Latencia)\n");
        printf("5. Simular caida de enlace y recalcular ruta\n");
        printf("6. Restaurar enlace caido\n");
        printf("0. Salir y liberar memoria\n");
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1) {
            printf("Entrada invalida.\n");
            limpiar_buffer();
            opcion = -1;
            continue;
        }

        if (opcion == 1) {
            mostrar_listas_adyacencia(&grafo);
        } else if (opcion == 2) {
            mostrar_visualizacion_ascii(&grafo);
        } else if (opcion == 3) {
            mostrar_nodos_aislados(&grafo);
        } else if (opcion == 4) {
            char c_ori = leer_letra_nodo("Nodo origen: ");
            char c_des = leer_letra_nodo("Nodo destino: ");
            int idx_ori = buscar_indice_nodo(&grafo, c_ori);
            int idx_des = buscar_indice_nodo(&grafo, c_des);

            if (idx_ori == -1 || idx_des == -1) {
                printf("Error: alguno de los nodos ingresados no existe.\n");
                continue;
            }

            int crit_op = 0;
            printf("Criterio (0 = Costo, 1 = Latencia): ");
            if (scanf("%d", &crit_op) != 1 || (crit_op != 0 && crit_op != 1)) {
                printf("Criterio invalido.\n");
                limpiar_buffer();
                continue;
            }

            CriterioRuta crit = (crit_op == 0) ? CRITERIO_COSTO : CRITERIO_LATENCIA;
            ResultadoRuta res = calcular_ruta_dijkstra(&grafo, idx_ori, idx_des, crit);
            MetricasRuta m = calcular_metricas_ruta(&grafo, &res);
            mostrar_resultado_ruta(&grafo, idx_ori, idx_des, crit, &res, &m);
        } else if (opcion == 5) {
            char f_ori = leer_letra_nodo("Enlace a caer - Origen: ");
            char f_des = leer_letra_nodo("Enlace a caer - Destino: ");
            char e_ori = leer_letra_nodo("Evaluar ruta desde origen: ");
            char e_des = leer_letra_nodo("Evaluar ruta hacia destino: ");

            int idx_f_ori = buscar_indice_nodo(&grafo, f_ori);
            int idx_f_des = buscar_indice_nodo(&grafo, f_des);
            int idx_e_ori = buscar_indice_nodo(&grafo, e_ori);
            int idx_e_des = buscar_indice_nodo(&grafo, e_des);

            if (idx_e_ori == -1 || idx_e_des == -1) {
                printf("Error: nodos de evaluacion de ruta invalidos.\n");
                continue;
            }

            int crit_op = 0;
            printf("Criterio (0 = Costo, 1 = Latencia): ");
            if (scanf("%d", &crit_op) != 1 || (crit_op != 0 && crit_op != 1)) {
                printf("Criterio invalido.\n");
                limpiar_buffer();
                continue;
            }

            CriterioRuta crit = (crit_op == 0) ? CRITERIO_COSTO : CRITERIO_LATENCIA;
            ReporteFalla rep = simular_caida_enlace(&grafo, idx_f_ori, idx_f_des, idx_e_ori, idx_e_des, crit);
            mostrar_reporte_falla(&grafo, &rep);
        } else if (opcion == 6) {
            char r_ori = leer_letra_nodo("Enlace a restaurar - Origen: ");
            char r_des = leer_letra_nodo("Enlace a restaurar - Destino: ");
            int idx_r_ori = buscar_indice_nodo(&grafo, r_ori);
            int idx_r_des = buscar_indice_nodo(&grafo, r_des);

            EstadoOperacionFalla est = restaurar_enlace(&grafo, idx_r_ori, idx_r_des);
            if (est == ESTADO_FALLA_OK) {
                printf("Enlace %c -> %c restaurado (activo = 1).\n", r_ori, r_des);
            } else if (est == ESTADO_FALLA_YA_ACTIVO) {
                printf("Aviso: el enlace ya se encuentra activo.\n");
            } else {
                printf("Error: no se pudo restaurar el enlace indicado.\n");
            }
        } else if (opcion == 0) {
            printf("Liberando memoria y cerrando programa...\n");
        } else {
            printf("Opcion no reconocida.\n");
        }

    } while (opcion != 0);

    liberar_grafo(&grafo);
    return 0;
}