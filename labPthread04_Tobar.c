/*#######################################################################################
# Universidad:    Pontificia Universidad Javeriana
# Facultad:       Facultad de Ingeniería
# Carrera:        Ingeniería de Sistemas
# Archivo:        labPthread04_Tobar.c
# Autor:          David Tobar
# Fecha:          2025-11-04
#
# Descripción:
#   Programa  que crea tres hilos POSIX (pthread). Cada hilo ejecuta
#   una función que incrementa un contador compartido dentro de una sección
#   crítica protegida por un mutex, simula trabajo con un bucle pesado e
#   informa inicio y fin de su trabajo.
######################################################################################*/

#include <stdio.h>               // incluye funciones de entrada/salida (printf)
#include <pthread.h>             // incluye la API POSIX threads (pthread_create, pthread_join, mutex)
#include <string.h>              // incluye strerror para convertir códigos de error a texto
#include <stdlib.h>              // incluye utilidades generales (exit, malloc si se necesitara)

/* Identificadores de los hilos: arreglo para hasta tres hilos */
pthread_t tid[3];                // almacena pthread_t de cada hilo

/* Contador compartido incrementado por los hilos dentro de la sección crítica */
int counter;                      // variable compartida

/* Mutex para proteger la sección crítica que modifica 'counter' */
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER; // mutex inicializado estáticamente

//Función que ejecuta cada hilo
void* compute(void* arg) {
    unsigned long i = 0;          // variable local para el bucle simulado de trabajo

    pthread_mutex_lock(&lock);    // bloquear el mutex antes de modificar 'counter'
    counter += 1;                 // incrementar el contador compartido de forma segura
    printf("\nJob %d has started\n", counter); // notificar inicio del trabajo para este hilo

    /* bucle que simula trabajo intensivo; aquí no se hace I/O ni operaciones críticas */
    for (i = 0; i < 0xFFFFFFFF; i++);

    printf("\nJob %d has finished\n", counter); // notificar finalización del trabajo
    pthread_mutex_unlock(&lock);  // liberar el mutex para que otro hilo pueda entrar

    return NULL;                  // retornar NULL al sistema de hilos
}

/* ------------------------------------------------------------------
 * main: crea tres hilos que ejecutan compute y espera su terminación
 * ------------------------------------------------------------------ */
int main(void) {
    int i = 0;                    // índice para crear hilos
    int error;                    // captura códigos de error de pthread_create

    /* crear tres hilos */
    while (i < 3) {
        error = pthread_create(&(tid[i]), NULL, &compute, NULL); // crear hilo i
        if (error != 0)
            printf("\nThread can't be created: [%s]\n", strerror(error)); // mostrar posible error
        i++;                      // avanzar al siguiente índice
    }

    /* esperar a que los tres hilos terminen */
    pthread_join(tid[0], NULL);   // esperar primer hilo
    pthread_join(tid[1], NULL);   // esperar segundo hilo
    pthread_join(tid[2], NULL);   // esperar tercer hilo

    return 0;                     // terminar programa con código 0
}
/*

- Salida esperada:
  El programa imprimirá tres pares de líneas similares a:
    Job 1 has started
    Job 1 has finished
    Job 2 has started
    Job 2 has finished
    Job 3 has started
    Job 3 has finished

  La función compute toma el mutex al inicio y lo libera al final, por lo que
  cada hilo ejecuta la sección "trabajo simulado" de forma exclusiva.
  Es decir, la ejecución de los hilos es serializada por el mutex (no hay
  paralelismo durante el bucle pesado).

*/