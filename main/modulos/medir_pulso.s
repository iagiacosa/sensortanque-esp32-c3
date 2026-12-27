#hacemos visible la etiqueta para el enlazador (linker), asi main.c y medir_pulso.h puedan llamarla
.section .text
.global medir_pulso_ciclos
.type medir_pulso_ciclos, @function

#registros GPIO del ESP32-C3
.equ GPIO_OUT_W1TS_REG, 0x60004008 #set: registro para poner en 1 (alto)
.equ GPIO_OUT_W1TC_REG, 0x6000400C #clear: registro para poner en 0 (bajo)
.equ GPIO_IN_REG, 0x6000403C #registro donde leemos el estado actual de todos los pines de entrada 

#contador de ciclos en esp
.equ CSR_MPCER, 0x7e0 #habilitarmos el contador de rendimiento
.equ CSR_MPCMR, 0x7e1 #modo del contador (contar ciclos)
.equ CSR_MPCCR, 0x7e2 #lectura del contador

#creamos las mascaras de pines (GPIO6=TRIG y GPIO7=ECHO)
.equ MASK_TRIG, (1<<6) #0x10->GPIO6 desplaza un 1 seis lugares a la izq: apunta al gpio 6
.equ MASK_ECHO, (1<<7) #0x08->GPIO7 desplaza un 1 siete lugares a la izq: apunta al gpio 7

#creamos las constantes de tiempo sabiendoq ue 1us=160 ciclos
.equ CICLOS_10US, 1600 #10us*160ciclos
.equ TIMEOUT_CICLOS,4800000 #limite de espera: 30ms*160000 ciclos (aprox 5 metros maximo)

medir_pulso_ciclos:
#Habilitamos y configuramos el contador de ciclos del ESP32-C3
#no usamos el mcycle porque espressif no implementa ese registro
li a1, 1
csrw CSR_MPCER, a1
csrw CSR_MPCMR, a1

#cargamos las direcciones base y mascaras en registros temporales
li t0, GPIO_OUT_W1TS_REG
li t1, GPIO_OUT_W1TC_REG
li t2, GPIO_IN_REG
li t3, MASK_TRIG
li t4,MASK_ECHO

#Aseguramos TRIG=0 antes de disparar
sw t3,0(t1)

#ponemos trig=1 y leemos mcycle de inicio del disparo
sw t3,0(t0)
csrr t5,CSR_MPCCR #leemos cuandos ciclos lleva contanto el procesador (inicio)
li t6,CICLOS_10US #nuestra meta son 10us a 160hz

esperar_10us:
csrr a1,CSR_MPCCR  #leemos ciclo actual
sub a1,a1,t5 #ciclos transcurridos: actual-inicio
bltu a1,t6,esperar_10us #si todavia no pasaron 10us entonces repetimos el bucle

#cuandfo llega a 10us ponemos trig=0
sw t3,0(t1)

#esperamos el flaco de subida en echo con timeout
csrr t5,CSR_MPCCR
li t6,TIMEOUT_CICLOS

esperar_subida:
lw a1,0(t2) #leemos GPIO_IN_REG (estado de todos los pines)
and a1,a1,t4 #aislamos solo el bit de ECHO
bnez a1,echo_en_alto #si bit 3!=0, entonces echo subio a 1

csrr a2,CSR_MPCCR
sub a2,a2,t5 
bltu a2,t6,esperar_subida
j timeout_error # si supero los 30ms sin subir, salir con 0

echo_en_alto:
#guardamos el ciclo exacto del flanco de subida dodne ECHO paso a 1
csrr t5,CSR_MPCCR

esperar_bajada:
lw a1,0(t2) #leemos GPIO_IN_REG (estado de todos los pines)
and a1,a1,t4 #aislamos solo el bit de ECHO
beqz a1,echo_bajo #si bit3==0, entonces ECHO bajo a 0 (terminó el pulso)

csrr a2,CSR_MPCCR
sub a2,a2,t5
bltu a2,t6,esperar_bajada
j timeout_error #si supero 30 ms en alto, salir con 0

echo_bajo: 
csrr a2,CSR_MPCCR #leemos el ciclo exacto en que ECHO bajo a 0
sub a0,a2,t5 #a0=duracion del pulso en ciclos de reloj
ret  #volvemos a C devolviendo a0

timeout_error:
li a0,0
ret
