/*#######################################################################################
# Universidad:    Pontificia Universidad Javeriana
# Facultad:       Facultad de Ingeniería
# Carrera:        Ingeniería de Sistemas
# Archivo:        labPthread06_Tobar.c
# Autor:          David Tobar
# Fecha:          2025-11-04
#
# Descripción:
#   Programa que crea 20 hilos; cada hilo calcula el cuadrado de su índice y
#   lo suma a la variable global 'acumulado'. La actualización se protege con
#   un mutex 'bloqueoCC'. El main espera a los hilos y luego imprime el total.
######################################################################################*/

#include <stdio.h>      // printf, E/S estándar
#include <stdlib.h>     // funciones generales (exit, etc.)
#include <stdint.h>     // intptr_t para convertir punteros <-> enteros
#include <pthread.h>    // API POSIX threads

int acumulado = 0;               // variable global que acumula la suma de cuadrados

/* mutex para proteger la sección crítica que modifica 'acumulado' */
pthread_mutex_t bloqueoCC = PTHREAD_MUTEX_INITIALIZER; // inicialización estática del mutex

/* función que ejecutará cada hilo:
   - recibe un entero pasado como void* (convertido vía intptr_t)
   - calcula xi*xi y lo añade a 'acumulado' dentro de la sección crítica */
void *cuadrados(void *x) {
    int xi = (intptr_t)x;                 // recuperar el entero pasado como argumento
    pthread_mutex_lock(&bloqueoCC);       // entrar en sección crítica
    acumulado += xi * xi;                 // actualizar acumulado de forma segura
    pthread_mutex_unlock(&bloqueoCC);     // salir de la sección crítica
    return NULL;                          // retornar NULL conforme a convención pthread
}

int main() {
    pthread_t WorkersTh[20];              // arreglo para almacenar los pthread_t de los 20 hilos

    /* crear 20 hilos; cada hilo recibe i+1 como argumento */
    for (int i = 0; i < 20; i++)
        pthread_create(&WorkersTh[i], NULL, &cuadrados, (void *)(intptr_t)(i + 1));
        /* nota: no se verifica el valor de retorno de pthread_create aquí */

    /* esperar a que cada hilo termine */
    for (int i = 0; i < 20; i++) {
        void *ret;                        // variable local para recoger el valor de retorno del hilo
        pthread_join(WorkersTh[i], &ret); // esperar al hilo i; ret recibirá NULL (lo devuelto por la función)
    }

    /* imprimir el resultado acumulado (se espera que sea 1^2 + ... + 20^2 = 2870) */
    printf("Valor suma cuadrados = %d \n", acumulado);

    return 0;                             // terminar programa correctamente
}


/*#######################################################################################
# ANÁLISIS DE RESULTADOS
#
# Cálculo esperado:
#   1² + 2² + 3² + ... + 20² = 2870
#
# Resultado esperado de salida (una ejecución):
#   Valor suma cuadrados = 2870
#
# Si se ejecuta 100 veces, el resultado será siempre el mismo:
#   100 Valor suma cuadrados = 2870
#
# Si se elimina el mutex, pueden ocurrir condiciones de carrera,
# generando valores inconsistentes menores a 2870.
#
# Conclusión:
#   - La sincronización con mutex asegura consistencia en accesos concurrentes.
#   - El programa ilustra correctamente el uso de pthreads y exclusión mutua.
#######################################################################################*/
