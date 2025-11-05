/*#######################################################################################
# Universidad:    Pontificia Universidad Javeriana
# Facultad:       Facultad de Ingeniería
# Carrera:        Ingeniería de Sistemas
# Archivo:        labPthread03_Tobar.c
# Autor:          David Tobar
# Fecha:          2025-11-04
#
# Descripción:
#   Programa de ejemplo que demuestra sincronización entre dos hilos usando
#   mutexes y una condición (pthread_cond). Un hilo incrementa el contador
#   salvo cuando el contador está dentro de un intervalo; el otro hilo
#   despierta/continúa la ejecución cuando corresponde. El programa finaliza
#   cuando el contador alcanza COUNT_DONE.
######################################################################################*/
#include <stdio.h>      //  incluye funciones de entrada/salida (printf)
#include <pthread.h>    //  incluye la API POSIX threads (pthread_create, mutex, cond)
#include <stdlib.h>     //  incluye exit, EXIT_SUCCESS/FAILURE
#include <unistd.h>     //  incluye sleep/usleep si se usan (opcional)

/* Mutex para proteger el acceso a 'count' (sección crítica). */
pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER; //  mutex para proteger contador

/* Mutex usado con la condición para coordinar espera/señalización. */
pthread_mutex_t condition_mutex = PTHREAD_MUTEX_INITIALIZER; //  mutex para la condición

/* Variable de condición que permite a un hilo esperar hasta que otro
   hilo lo despierte mediante pthread_cond_signal. */
pthread_cond_t condition_cond = PTHREAD_COND_INITIALIZER; //  variable de condición

/* Contador compartido entre hilos. */
int count = 0; //  contador compartido, inicia en 0

#define COUNT_DONE 15   //  valor en el que ambos hilos deben terminar
#define COUNT_HALT1 4   //  inicio del intervalo donde count01 debe esperar
#define COUNT_HALT2 11  //  fin del intervalo donde count01 debe esperar

//Funcion que ejecuta el hilo 1 (count01)
void *count01(void *arg) {            // definición de la función del hilo 1
    (void)arg;                        // ignora el argumento (no usado)

    for (;;) {                        //  bucle infinito hasta condición de salida
        /* proteger la condición: comprobar si debe esperar */
        pthread_mutex_lock(&condition_mutex); //  bloquear mutex de condición antes de comprobar
        while (count >= COUNT_HALT1 && count <= COUNT_HALT2) { //  si count está en el intervalo...
            /* espera hasta que otro hilo haga pthread_cond_signal */
            pthread_cond_wait(&condition_cond, &condition_mutex); //  esperar y desbloquear condition_mutex hasta señal
        }                             //  al volver de pthread_cond_wait, condition_mutex está bloqueado
        pthread_mutex_unlock(&condition_mutex); // desbloquear mutex de condición tras la comprobación

        /* incrementar el contador dentro de la sección crítica */
        pthread_mutex_lock(&count_mutex); //  bloquear mutex que protege 'count'
        count++;                          //  incrementar el contador compartido
        printf("Counter value functionCount == 01 ==: %d\n", count); //  imprimir valor actual de count
        pthread_mutex_unlock(&count_mutex); //  desbloquear mutex de 'count'

        /* condición de terminación del hilo */
        if (count >= COUNT_DONE) return NULL; //  salir si se alcanzó el tope
    }                                   //  fin del bucle (no se llega aquí por el return)
}                                 

// definición de la función del hilo 2
void *count02(void *arg) {            //  definición de la función del hilo 2
    (void)arg;                        //  ignora el argumento (no usado)

    for (;;) {                        //  bucle infinito hasta condición de salida
        /* comprueba y potencialmente señaliza a count01 */
        pthread_mutex_lock(&condition_mutex); //  bloquear mutex de condición antes de comprobar
        if (count < COUNT_HALT1 || count > COUNT_HALT2) { //  si count está fuera del intervalo...
            /* despierta a un hilo que esté esperando en la condición */
            pthread_cond_signal(&condition_cond); //  enviar señal para despertar un waiter
        }                             
        pthread_mutex_unlock(&condition_mutex); //  desbloquear mutex de condición

        /* incrementar el contador dentro de la sección crítica */
        pthread_mutex_lock(&count_mutex); //  bloquear mutex que protege 'count'
        count++;                          //  incrementar el contador compartido
        printf("Counter value functionCount == 02 ==: %d\n", count); //  imprimir valor actual de count
        pthread_mutex_unlock(&count_mutex); //  desbloquear mutex de 'count'

        /* condición de terminación del hilo */
        if (count >= COUNT_DONE) return NULL; //  salir si se alcanzó el tope
    }                                  
}                                       

/* --------------------------------------------------------------------------
 * main:
 *  - Crea dos hilos que ejecutan count01 y count02.
 *  - Espera (pthread_join) a que ambos terminen.
 * -------------------------------------------------------------------------- */
int main(void) {                       //  entrada principal del programa
    pthread_t thread1, thread2;        //  identificadores de hilo
    int rc;                            //  variable para códigos de retorno

    /* crear hilo que ejecuta count01 */
    rc = pthread_create(&thread1, NULL, count01, NULL); //  crear thread1
    if (rc != 0) {                     //  comprobar error en creación
        fprintf(stderr, "Error: pthread_create thread1 -> %d\n", rc); //  informar error
        exit(EXIT_FAILURE);            //  terminar si falla
    }

    /* crear hilo que ejecuta count02 */
    rc = pthread_create(&thread2, NULL, count02, NULL); // crear thread2
    if (rc != 0) {                     //  comprobar error en creación
        fprintf(stderr, "Error: pthread_create thread2 -> %d\n", rc); //  informar error
        exit(EXIT_FAILURE);            //  terminar si falla
    }

    /* esperar a que ambos hilos terminen */
    pthread_join(thread1, NULL);       //  esperar a thread1 termine
    pthread_join(thread2, NULL);       //  esperar a thread2 termine

    /* limpieza  */
    pthread_mutex_destroy(&count_mutex);      //  destruir mutex count_mutex
    pthread_mutex_destroy(&condition_mutex);  //  destruir mutex condition_mutex
    pthread_cond_destroy(&condition_cond);    // destruir la variable de condición

    return 0;                          
}                                     

/*
 Análisis breve de la salida:
 - Salida esperada: impresiones intercaladas de ambos hilos con el contador
   aumentando hasta COUNT_DONE (15).
 - Comportamiento observable: las líneas aparecen en orden no determinista
    pero el contador crece monotonamente.
 - Riesgo y efecto en la salida: la condición/predicado y la actualización
   usan mutex diferentes (condition_mutex vs count_mutex). Esto puede provocar
   señales perdidas o lecturas inconsistentes de la condición, cambiando el
   patrón de espera/señal (aunque en muchas ejecuciones el programa termina).

*/