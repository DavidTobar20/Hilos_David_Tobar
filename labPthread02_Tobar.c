/*#######################################################################################
# Universidad:    Pontificia Universidad Javeriana
# Facultad:       Facultad de Ingeniería
# Carrera:        Ingeniería de Sistemas
# Archivo:        labpthread02_Tobar.c
# Autor:          David Tobar
# Fecha:          2025-11-04
#
# Descripción:
#   Programa  que crea múltiples hilos POSIX (pthread). Cada hilo
#   imprime su número e identificador de hilo y actualiza un contador global
#   protegido por un mutex para demostrar la sincronización de secciones críticas.
#######################################################################################*/
#include <stdio.h> //libreria estandar de entrada y salida
#include <stdlib.h> //libreria estandar de utilidades
#include <pthread.h> //libreria estandar de hilos

#define NTHREADS 10 //definicion del numero de hilos
pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER; //inicializacion del mutex
int counter = 0; //contador global

void *thread_function(void *arg) { //funcion que ejecutara cada hilo
    int t = *((int *)(arg)); //conversion de tipo void a int
    printf("Thread number: %d | Thread ID %ld\n", t, pthread_self()); //imprime el numero e ID del hilo
    pthread_mutex_lock(&mutex1); //bloqueo del mutex
    counter++;//incremento del contador global
    pthread_mutex_unlock(&mutex1); //desbloqueo del mutex
    return NULL; //retorno nulo
}

int main() {
    pthread_t thread_id[NTHREADS]; //declaracion de hilos
    int i; //variable de iteracion

    for(i = 0; i < NTHREADS; i++) { //creacion de hilos
        pthread_create(&thread_id[i], NULL, thread_function, &i); //creacion del hilo
    }

   
    printf("Final counter value: %d\n", counter); //imprime el valor final del contador
    return 0;
}

/* Análisis breve de la salida (para colocar en comentarios):
 - Salida esperada: varias líneas "Thread number: X | Thread ID Y" (una por hilo).
     * El número X suele ser incorrecto o repetido porque todos los hilos reciben la misma
       dirección de la variable de bucle (&i); por tanto imprimen el valor actual de i,
       no el valor que tenía al crear el hilo.
     * Las líneas aparecen en orden no determinista debido al interleaving de hilos.
 - Seguridad: el incremento de 'counter' está protegido por mutex (cada incremento individual
   es seguro), pero la sincronización global (esperar a que los hilos terminen antes de leer
   el valor final) no se realiza.
.
*/