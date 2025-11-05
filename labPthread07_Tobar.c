/*#######################################################################################
# Universidad:    Pontificia Universidad Javeriana
# Facultad:       Facultad de Ingeniería
# Carrera:        Ingeniería de Sistemas
# Archivo:        labPthread07_Tobar.c
# Autor:          David Tobar
# Fecha:          2025-11-04
#
# Descripción:
#   Programa con dos hilos: uno que "reporta" el valor de una variable
#   y otro que la "asigna". El código incluye stubs para usar mutex/condición
#   (comentados) que evitarían condiciones de carrera si se activan.
######################################################################################*/

#include <stdio.h>      // entrada/salida (printf)
#include <stdlib.h>     // utilidades generales (exit, malloc si se necesitara)
#include <pthread.h>    // pthreads: creación, join, mutex, cond
#include <stdint.h>     // intptr_t para convertir punteros/enteros si se usa
#include <stdbool.h>    // tipo bool, true/false

int valor = 100;         // variable compartida entre hilos, inicializada a 100
bool notificar = false;  // flag que indicaría si ya se debe reportar (no usado activo)

/* mutex/condicion declarados e inicializados estáticamente (no usados en la versión actual) */
pthread_mutex_t bloqueoCC = PTHREAD_MUTEX_INITIALIZER; // mutex para proteger variables compartidas
pthread_cond_t condiCC = PTHREAD_COND_INITIALIZER;     // condición para coordinar espera/señal

/* función que ejecutaría el hilo reportador */
void *reportar(void *nousada){
    /* versión segura con mutex/condición (comentada):
       pthread_mutex_lock(&bloqueoCC);
       while(!notificar) {
           pthread_cond_wait(&condiCC, &bloqueoCC);
       }
       // al salir del wait, la condición se cumple y bloqueoCC está tomado
    */
    printf("\n\tEl valor es: %d\n", valor); // imprime el valor actual de 'valor' (condición de carrera posible)
    // pthread_mutex_unlock(&bloqueoCC); // liberar mutex si se hubiera tomado
    return NULL; // retorno NULL por convención pthread
}

/* función que ejecutará el hilo asignador */
void *asignar(void *nousada){
    valor = 20; // asigna directamente la variable compartida (sin sincronización en esta versión)
    /* versión segura con mutex/condición (comentada):
       pthread_mutex_lock(&bloqueoCC);
       notificar = true;
       pthread_cond_signal(&condiCC);
       pthread_mutex_unlock(&bloqueoCC);
    */
    return NULL; // retornar NULL
}

int main(){
    pthread_t reporte, asigne; // identificadores de los dos hilos

    /* crear hilo reportador y asignador (no se verifica retorno de pthread_create) */
    pthread_create(&reporte, NULL, &reportar, NULL);
    pthread_create(&asigne, NULL, &asignar, NULL);

    void *nousada; // variable para recoger retornos de pthread_join (no usada)
    pthread_join(reporte, &nousada); // esperar a que termine el hilo reportar
    pthread_join(asigne, &nousada);  // esperar a que termine el hilo asignar

    return 0; // fin del programa
}

/*
Análisis de resultados:

Cuando se ejecuta el programa una sola vez, los resultados pueden variar
debido a la ejecución concurrente de los hilos y la falta de sincronización
(uso inadecuado o ausencia de mutex). Esto genera condiciones de carrera,
donde los hilos compiten por modificar variables compartidas al mismo tiempo,
produciendo resultados no deterministas.

Al ejecutar el programa 100 o 1000 veces seguidas con el comando:
for i in {1..1000}; do ./labPthread07_Tobar; done | sort | uniq -c
se observa que las salidas no son iguales en cada ejecución. 
Esto confirma que el programa no es determinista y que los hilos 
interfieren entre sí, afectando el resultado final de la variable compartida.

Conclusión:
La variación en los resultados se debe a condiciones de carrera. 
Para obtener resultados consistentes, se deben usar mecanismos 
de sincronización como pthread_mutex_t o semáforos.
*/
