#include <stdio.h> //para mandar texto a la pantalla y leer las teclas
#include <stdlib.h> //atoi nos permite convertir un texto como "34" en el numero entero 34
#include <ctype.h> //isdigit nos permite saber si un caracter es un digito del 0 al 9
#include "freertos/FreeRTOS.h"
#include "freertos/task.h" //sistema en tiempo real que corre la ESP32-C3

//funcion que devuelve un número entero con la altura del tanque y no recibe ningun dato de entrada
int ingresar_altura_tanque_cm(void) {
    char buf[16]; //arreglo de 16 caracteres donde guardamos lo que escribimos, ejemplo 3, 4 y por ultimo un \0 para marcar que termina el texto
    int idx = 0; //posicion actual dentro del buffer

    printf("\nEscribi la altura (3 a 450) y apreta Enter:\n"); 
    fflush(stdout); //forzamos que salga ahora mismo el msj sin quedarse guardado esperando

    while (1) { //repetimos para siempre hasta que haya un return valido
        int c = getchar(); //intenta leer una tecla/byte de entrada
        //devuelve un entero porque si no hay nada disponible devuelve EOF(un valor especial distitno de cualqueir caracter)
        if (c == EOF) { //si no llego ningun byte todavia
            vTaskDelay(pdMS_TO_TICKS(30)); //dormimos esta tarea 30 milisegundos para no trabar el procesador ni haer saltar el watchdog
            continue; //volvemos al principio del while
        }
        if (c == '\r' || c == '\n') { //si detecta que apretamos enter
            if (idx > 0) { //revisa si escribimos al menos un numero antes de apretar enter
                buf[idx] = '\0'; //cerramos el texto con '\0' que atoi necesita para saber donde termina la cadena
                int val = atoi(buf); //pasamos el texto a numero entero
                if (val >= 3 && val <= 450) { //si esta entre 3 y 450
                    printf("Leido: %d\n", val);
                    fflush(stdout);
                    return val; //sale de la función y devuelve ese numero al resto del programa
                }
                //si esta feura de rango pone el idx en cero para empezar a guardar un numero nuevo desde cero
                printf("Fuera de rango, proba de nuevo:\n");
                fflush(stdout);
                idx = 0;
            }
        } else if (isdigit(c) && idx < 15) { //comprobamos que lo que llegó sea un numero entre el 0 y el 9 (ignora letras,espacios o simbolos)
            //y tmb verificamos que no nos pasemos del tamaño del buffer
            buf[idx++] = (char)c; //guardamos el caracter y dsp sumamos 1 al indice
            putchar(c); 
            fflush(stdout); //mandamos el caracrter de vuelta a la salida para mostrarlo
        }
    }
}