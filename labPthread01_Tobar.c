/*#######################################################################################
# Universidad:    Pontificia Universidad Javeriana
# Facultad:       Facultad de Ingeniería
# Carrera:        Ingeniería de Sistemas
# Archivo:        labPthread01_Tobar.c
# Autor:          David Tobar
# Fecha:          2025-11-04
#
# Descripción:
#   Programa de ejemplo que crea dos hilos POSIX (pthread) y ejecuta una función
#   que imprime un mensaje. Sirve como laboratorio introductorio al uso de
#   hilos en C: creación con pthread_create, paso de argumentos y función de
#   ejecución del hilo.
#
#######################################################################################*/
#include <stdio.h> //libreria estandar de entrada y salida
#include <unistd.h> //libreria estandar de unix
#include <stdlib.h> //libreria estandar de utilidades
#include <string.h> //libreria estandar de cadenas
#include <fcntl.h> //libreria estandar de control de archivos
#include <sys/types.h> //libreria estandar de tipos de datos 
#include <sys/stat.h> //libreria estandar de estados de archivos
#include <pthread.h> //libreria estandar de hilos

void *print_funcion(void *ptr){//funcion que ejecutara el hilo
	char *mensaje; //puntero a char
	mensaje = (char *)ptr; //conversion de tipo void a char
	printf("Mensaje desde funcion: %s \n", mensaje); //imprime el mensaje 

}

int main (int argc, char *argv[]){ 

	pthread_t hilo1, hilo2; //declaracion de hilos
	char *mensaje01 = "soy el hilo 1"; //mensaje para el hilo 1
	char *mensaje02 = "soy el hilo 2"; //mensaje para el hilo 2
	int men01 = pthread_create(&hilo1, NULL, print_funcion,(void * )mensaje01);//creacion del hilo 1
	int men02 = pthread_create(&hilo2, NULL, print_funcion,(void * )mensaje02); //creacion del hilo 2

	printf("Hilo 1= %d\n", men01); //imprime el estado del hilo 1
	printf("Hilo 2= %d\n", men02); //imprime el estado del hilo 2

	return 0;
}

/*
Breve análisis de la salida:

- El programa imprimirá dos líneas desde los hilos del tipo:
    "Mensaje desde funcion: soy el hilo 1"
    "Mensaje desde funcion: soy el hilo 2"
  El orden entre estas dos líneas no es determinista (depende del scheduler).

- Además el main imprime los códigos devueltos por pthread_create:
    "Hilo 1= 0"
    "Hilo 2= 0"
  (0 indica creación exitosa). Esos prints suelen aparecer antes o entre las líneas
  producidas por los hilos, según el timing.

- Comportamiento no garantizado:
  Como no se hace pthread_join ni se espera, es posible que el proceso termine
  antes de que alguno de los hilos alcance su printf; en ese caso no se vera las
  líneas de los hilos en la salida. 
*/