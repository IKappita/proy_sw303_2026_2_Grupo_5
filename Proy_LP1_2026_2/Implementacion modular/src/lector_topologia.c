#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "lector_topologia.h"

static int es_letra_mayuscula_valida(const char *token) {
    if (!token) return 0;
    if (strlen(token) != 1) return 0;
    return isalpha((unsigned char)token[0]) && isupper((unsigned char)token[0]);
}

static int es_real_no_negativo(double val) {
    return isfinite(val) && val >= 0.0;
}

int cargar_topologia(const char *ruta_archivo, Grafo *g) {
    if (!ruta_archivo || !g) return 0;

    FILE *fp = fopen(ruta_archivo, "r");
    if (!fp) {
        fprintf(stderr, "Error: no se pudo abrir el archivo '%s'.\n", ruta_archivo);
        return 0;
    }

    liberar_grafo(g);
    inicializar_grafo(g);

    char linea[256];
    int linea_actual = 0;

    // Leer primera linea: <n_nodos> <n_enlaces>
    int n_nodos_esperados = 0;
    int n_enlaces_esperados = 0;
    char extra[64];

    if (!fgets(linea, sizeof(linea), fp)) {
        fprintf(stderr, "Error: el archivo '%s' esta vacio.\n", ruta_archivo);
        fclose(fp);
        return 0;
    }
    linea_actual++;

    if (sscanf(linea, " %d %d %63s", &n_nodos_esperados, &n_enlaces_esperados, extra) != 2) {
        fprintf(stderr, "Error en linea %d: formato invalido en encabezado (se esperaba '<n_nodos> <n_enlaces>').\n", linea_actual);
        fclose(fp);
        return 0;
    }

    if (n_nodos_esperados <= 0 || n_nodos_esperados > MAX_NODOS) {
        fprintf(stderr, "Error en linea %d: cantidad de nodos invalida (%d). Debe estar entre 1 y %d.\n",
                linea_actual, n_nodos_esperados, MAX_NODOS);
        fclose(fp);
        return 0;
    }

    if (n_enlaces_esperados < 0) {
        fprintf(stderr, "Error en linea %d: cantidad de enlaces no puede ser negativa (%d).\n",
                linea_actual, n_enlaces_esperados);
        fclose(fp);
        return 0;
    }

    // Leer declaracion de nodos
    int nodos_leidos = 0;
    while (nodos_leidos < n_nodos_esperados) {
        if (!fgets(linea, sizeof(linea), fp)) {
            fprintf(stderr, "Error: se esperaban %d nodos y el archivo termino antes.\n", n_nodos_esperados);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }
        linea_actual++;

        char tok_nodo[64];
        if (sscanf(linea, " %63s %63s", tok_nodo, extra) != 1 || !es_letra_mayuscula_valida(tok_nodo)) {
            fprintf(stderr, "Error en linea %d: declaracion de nodo invalida.\n", linea_actual);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }

        if (registrar_nodo(g, tok_nodo[0]) == -1) {
            fprintf(stderr, "Error en linea %d: nodo duplicado '%c'.\n", linea_actual, tok_nodo[0]);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }
        nodos_leidos++;
    }

    // Leer declaracion de enlaces
    int enlaces_leidos = 0;
    while (enlaces_leidos < n_enlaces_esperados) {
        if (!fgets(linea, sizeof(linea), fp)) {
            fprintf(stderr, "Error: se esperaban %d enlaces y el archivo termino antes.\n", n_enlaces_esperados);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }
        linea_actual++;

        char tok_ori[64], tok_des[64];
        double costo = 0.0, latencia = 0.0;

        if (sscanf(linea, " %63s %63s %lf %lf %63s", tok_ori, tok_des, &costo, &latencia, extra) != 4) {
            fprintf(stderr, "Error en linea %d: formato de enlace invalido (se esperaba '<ori> <des> <cos> <lat>').\n", linea_actual);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }

        if (!es_letra_mayuscula_valida(tok_ori) || !es_letra_mayuscula_valida(tok_des)) {
            fprintf(stderr, "Error en linea %d: identificadores de origen/destino invalidos.\n", linea_actual);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }

        int idx_ori = buscar_indice_nodo(g, tok_ori[0]);
        int idx_des = buscar_indice_nodo(g, tok_des[0]);
        if (idx_ori == -1 || idx_des == -1) {
            fprintf(stderr, "Error en linea %d: nodo no declarado en enlace %c -> %c.\n",
                    linea_actual, tok_ori[0], tok_des[0]);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }

        if (!es_real_no_negativo(costo) || !es_real_no_negativo(latencia)) {
            fprintf(stderr, "Error en linea %d: costo o latencia invalidos/negativos (%.2f, %.2f).\n",
                    linea_actual, costo, latencia);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }

        if (existe_enlace(g, idx_ori, idx_des)) {
            fprintf(stderr, "Error en linea %d: enlace duplicado %c -> %c.\n",
                    linea_actual, tok_ori[0], tok_des[0]);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }

        if (!agregar_enlace(g, idx_ori, idx_des, costo, latencia)) {
            fprintf(stderr, "Error en linea %d: no se pudo agregar el enlace %c -> %c.\n",
                    linea_actual, tok_ori[0], tok_des[0]);
            liberar_grafo(g);
            fclose(fp);
            return 0;
        }

        enlaces_leidos++;
    }

    fclose(fp);
    return 1;
}