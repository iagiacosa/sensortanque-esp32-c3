//este archivo declara la fucnión publica para que el main pueda llamarla sin tener}
//todo en un mismo archivo

#ifndef TANQUE_CONFIG_H //evitamos que este archivo se incluya dos veces
#define TANQUE_CONFIG_H 

//solicita por UART la altura total del tanque en centimetros,
//valida que sean numeros positivos y devuelve el valor entero

int ingresar_altura_tanque_cm(void);

#endif