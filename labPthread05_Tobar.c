/*#######################################################################################
# Universidad:    Pontificia Universidad Javeriana
# Facultad:       Facultad de Ingeniería
# Carrera:        Ingeniería de Sistemas
# Archivo:        labPthread05_Tobar.c
# Autor:          David Tobar
# Fecha:          2025-11-04
#
# Descripción:
#   Programa que crea 20 hilos POSIX (pthread). Cada hilo calcula el cuadrado
#   de su índice (1..20) y lo acumula en una variable global.
######################################################################################*/

#include <stdio.h>      // incluye funciones de E/S (printf)
#include <stdlib.h>     // incluye utilidades generales (exit, EXIT_FAILURE)
#include <stdint.h>     // proporciona intptr_t para convertir punteros <-> enteros
#include <pthread.h>    // API POSIX threads (pthread_create, pthread_join, mutexes, etc.)

/* variable global que acumula la suma de los cuadrados calculados por los hilos */
int acumulado = 0;     // inicio en 0; acceso concurrente sin protección -> riesgo de condición de carrera

/* función que ejecutará cada hilo: recibe un entero pasado como void* */
void *cuadrados(void *x) {           // inicio de la función de hilo
    int xi = (intptr_t)x;            // recuperar el entero pasado como (void*)(intptr_t)valor
    acumulado += xi * xi;            // calcular xi^2 y sumar a la variable global (no mutex -> no seguro)
    return NULL;                     // retornar NULL según convención pthread
}                                    // fin de la función cuadrados

int main () {                        // función principal
    pthread_t WorkersTh[20];         // arreglo de identificadores de hilo (20 hilos)
    for (int i = 0; i < 20; i++)     // bucle para crear los 20 hilos
        pthread_create(&WorkersTh[i], NULL, &cuadrados, (void *)(intptr_t)(i + 1)); // crear hilo i que ejecuta cuadrados con argumento i+1

    for (int i = 0; i < 20; i++) {   // bucle para hacer join de cada hilo
        void *retorno;               // variable local para capturar el valor de retorno del hilo (sombrea nombre global si se usa igual)
        pthread_join(WorkersTh[i], &retorno); // esperar a que termine el hilo i y recoger su retorno (NULL)
    }                                // fin del bucle de joins

    printf("Valor suma cuadrados = %d \n", acumulado); // imprimir el valor acumulado global (posible resultado incorrecto por race)
    return 0;                        // terminar main con código 0 (éxito)
}                                    // fin de main

/*

 - Resultado esperado (correcto): suma de cuadrados 1^2 + ... + 20^2 = 2870.
 - Comportamiento observado posible:
     * Si no hay sincronización (mutex), el valor impreso puede ser menor que 2870
       debido a pérdidas de actualizaciones por condiciones de carrera.
 - pthread_join garantiza que main espere a todos los hilos antes de imprimir,
   por eso la impresión ocurre al final, aunque el valor acumulado pueda estar
   incompleto si ocurrieron races.

*/