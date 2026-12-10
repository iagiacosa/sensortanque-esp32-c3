#ifndef TANQUE_CONFIG_H //evitamos que este archivo se incluya dos veces
#define TANQUE_CONFIG_H 

#include <stdio.h> //para mandar texto a la pantalla y leer las teclas
#include <stdlib.h> //atoi nos permite convertir un texto como "34" en el numero entero 34
#include <ctype.h> //isdigit nos permite saber si un caracter es un digito del 0 al 9
#include "freertos/FreeRTOS.h"
#include "freertos/task.h" //sistema en tiempo real que corre la ESP32-C3

//solicita por UART la altura total del tanque en centimetros,
//valida que sean numeros positivos y devuelve el valor entero

int ingresar_altura_tanque_cm(void);

#endif