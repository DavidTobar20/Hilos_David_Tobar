
/*#######################################################################################
# Universidad:    Pontificia Universidad Javeriana
# Facultad:       Facultad de Ingeniería
# Carrera:        Ingeniería de Sistemas
# Archivo:        labPthread08_Tobar.c
# Autor:          David Tobar
# Fecha:          2025-11-04
#
# Descripción:
#   Ejemplo con dos hilos: uno que espera y reporta el valor de una variable
#   y otro que la asigna y notifica. Se usa mutex + condición para sincronizar.
######################################################################################*/

#include <stdio.h>                              // incluye funciones de entrada/salida (printf, etc.)
#include <stdlib.h>                             // incluye utilidades generales (exit, malloc, free)
#include <pthread.h>                            // incluye la API POSIX threads (pthread_create, pthread_join, mutex, cond)
#include <stdint.h>                             // incluye intptr_t para convertir entre punteros e enteros
#include <stdbool.h>                            // incluye tipo bool y literales true/false

int valor = 100;                                // variable compartida inicializada a 100
bool notificar = false;                         // flag para señalizar que 'valor' fue actualizado

/*BloqueoCC: confiicon de carrera*/                // línea inválida: parece comentario mal escrito (no procede como comentario C)
pthread_mutex_t bloqueoCC = PTHREAD_MUTEX_INITIALIZER; // mutex para proteger sección crítica (inicialización estática)
pthread_cond_t condiCC = PTHREAD_COND_INITIALIZER;     // variable de condición asociada al mutex

void *reportar(void *nousada){                   // función del hilo "reportador", recibe argumento (no usado)
    
    pthread_mutex_lock(&bloqueoCC);              // toma el mutex para proteger comprobación/espera sobre 'notificar'
    while(!notificar){                           // mientras no esté notificado, esperar en la condición
        pthread_cond_wait(&condiCC, &bloqueoCC); // espera atómica: libera bloqueoCC y bloquea hasta señal; al despertar re-lock
    }
    
    printf("\n\tEl valor es: %d\n", valor);      // imprime el valor compartido (ejecutado con bloqueo tomado)
    pthread_mutex_unlock(&bloqueoCC);            // libera el mutex después de usar las variables compartidas
    return NULL;                                 // retorna NULL según convención pthread
}

void *asignar(void *nousada){                    // función del hilo "asignador"
    valor = 20;                                  // asigna nuevo valor a la variable compartida (se realiza fuera del mutex aquí)
    
    pthread_mutex_lock(&bloqueoCC);              // toma el mutex antes de modificar flag y señalizar
    notificar = true;                            // marca que el valor está listo
    pthread_cond_signal(&condiCC);               // envía señal para despertar a un waiter en pthread_cond_wait
    pthread_mutex_unlock(&bloqueoCC);            // libera el mutex después de actualizar estado
    

    return NULL;                                 // retorna NULL
}

int main(){                                      // función principal
    pthread_t reporte, asigne;                   // identificadores para los dos hilos
    pthread_create(&reporte, NULL, &reportar, NULL); // crea hilo reportador (no se comprueba retorno de error)
    pthread_create(&asigne, NULL, &asignar, NULL);   // crea hilo asignador (no se comprueba retorno de error)


    void *nousada;                               // variable para recoger retorno de pthread_join (no usada)
    pthread_join(reporte, &nousada);             // espera a que termine el hilo reportador
    pthread_join(asigne, &nousada);              // espera a que termine el hilo asignador
    
  return 0;                                      // termina el programa correctamente
}
/*
Análisis de resultados:

Este programa demuestra sincronización entre dos hilos usando mutex y variables
de condición. Un hilo espera a que se le notifique que una variable compartida
ha cambiado, y el otro hilo realiza la asignación y emite la señal.

Comportamiento esperado:
- El hilo "reportar" inicia, toma el mutex y entra en espera (pthread_cond_wait)
  hasta que la variable 'notificar' sea true.
- El hilo "asignar" cambia el valor de la variable compartida, toma el mutex,
  establece notificar = true, y luego llama a pthread_cond_signal() para
  despertar al hilo que está esperando.
- El hilo "reportar" se desbloquea, imprime el nuevo valor y termina.

Resultado:
La salida debe ser consistente y determinista:
    El valor es: 20
Esto ocurre porque el uso de mutex + condición elimina las condiciones de carrera
presentes en ejemplos anteriores.

Si se ejecuta 100 o 1000 veces con:
    for i in {1..1000}; do ./labPthread08_Tobar; done | sort | uniq -c
todas las salidas serán iguales, confirmando que la sincronización evita 
resultados aleatorios.

Conclusión:
El programa demuestra correctamente cómo coordinar hilos con variables de 
condición y mutex. Garantiza ejecución ordenada y evita condiciones de carrera.
*/
