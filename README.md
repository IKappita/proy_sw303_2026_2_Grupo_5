# Analizador de Redes y Rutas - Proyecto 07

## Integrantes
* Monteza Almeyda Christian Benjamin (202520261)
* Aliaga Nery Paola Andrea (20254045K)
* Antunez Salvador Jose Esteban (20252087H)
* Ordonez Bendezu Luis Antonio (20250113A)

**Asesor:** Mag. Juan Luis Herencia Guerra

## Descripción
Aplicación modular desarrollada en lenguaje C estándar para modelar y analizar una red de telecomunicaciones mediante grafos dirigidos ponderados. El sistema lee topologías desde archivos de texto, valida la información, construye listas de adyacencia y calcula rutas óptimas utilizando el algoritmo de Dijkstra optimizando de forma independiente por costo o latencia, además de simular fallas y restauraciones en los enlaces.

## Beneficios
* Permite evaluar escenarios de contingencia y cuellos de botella en redes de telecomunicaciones estáticas sin necesidad de desplegar infraestructura física ni protocolos de red reales.
* Garantiza un uso eficiente de la memoria dinámica en redes dispersas gracias a la representación mediante listas de adyacencia y un control estricto de liberación de recursos con `free`.

## Estructura del repositorio
* `Proy_LP1_2026_2/Documentos/`: Informe y presentación del proyecto.
* `Proy_LP1_2026_2/Implementacion modular/include/`: Cabeceras modulares (`.h`).
* `Proy_LP1_2026_2/Implementacion modular/src/`: Código fuente (`main.c` y módulos `.c`).
* `Proy_LP1_2026_2/Implementacion modular/pruebas/`: Archivos `.txt` de prueba de topologías y casos límite.

## Compilación y ejecución
Abre la carpeta `Implementacion modular` en la terminal y compila primero:

```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/*.c -o analizador_redes.exe -lm
