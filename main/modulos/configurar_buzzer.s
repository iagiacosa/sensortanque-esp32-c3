#hacemos visible la etiqueta para el enlazador (linker) 
#asi el .c puede llamarlo
.section .text
.global configurar_buzzer
.type configurar_buzzer, @function

#definimos los registros GPIO del ESP32-C3
.equ GPIO_OUT_W1TS_REG, 0x60004008 #set: registro para poner el pin en 1 (alto)
.equ GPIO_OUT_W1TC_REG, 0x6000400C #clear: registro para poner el pin en 0 (bajo)

#como el nucleo del ESP32-C3 no implemetna el mcycle, se usan los CSR de rendimiento
.equ CSR_MPCER, 0x7e0 #habilitar contador de rendimiento
.equ CSR_MPCMR, 0x7e1 #modo del contador (contar ciclos)
.equ CSR_MPCCR, 0x7e2 #registro de conteo de ciclos

#mascara del pin del buzzer (GPIO5)
.equ MASK_BUZZER, (1<<5) #0x20 -> GPIO5

#constantes de tiempo sabiendo que 1us=160 ciclos
.equ CICLOS_250US, 40000 # 250*160=40000 ciclos (medio periodo de una onda de 2kHz)
.equ CICLOS_1MS, 160000 # 1000*160=160000 ciclos (1ms)

configurar_buzzer:
  #reservamos la pila y guardamos ra,s0 y s1
  addi sp,sp,-16
  sw ra,12(sp)
  sw s0,8(sp)
  sw s1,4(sp)
  #copiamos los parametros recibidos desde C
  mv s0,a0 #s0:modo recibido
  mv s1,a1 #s1:duracion total en ms
  #habilitamos y configuramos el contador de ciclos
  #escribe 1 en CSR_MPCER y CSR_MPCMR para que CSR_MPCCR avance por ciclos de CPU
  li a1,1
  csrw CSR_MPCER,a1
  csrw CSR_MPCMR,a1
  #cargamos W1TS en a1, W1TC en a2 y MASK_BUZZER en a3
  li a1,GPIO_OUT_W1TS_REG
  li a2,GPIO_OUT_W1TC_REG
  li a3,MASK_BUZZER
  #dsp escribimos a3 en 0(a2) para arrancar en silencio
  sw a3,0(a2) 

repetir_patron:
  #verificamos si ya cumplimos el tiempo total s1<=0
  blez s1,fin_buzzer
  #evaluamos el modo recibido
  li t0,0
  beq s0,t0,modo_normal
  li t0,1
  beq s0,t0,modo_bajo
  li t0,2
  beq s0,t0,modo_lleno
  j fin_buzzer

modo_normal:
  #el buzzer permanece apagado durante 1 segundo (1000ms en silencio)
  li a0,1000
  jal t6,esperar_ms
  j siguiente_patron

modo_bajo:
  #generamos un tono de 150ms
  li a0,150
  jal t6,generar_tono
  #esperamos 850ms con el buzzer apagado
  li a0,850
  jal t6,esperar_ms
  #150ms + 850ms= 1000ms
  j siguiente_patron

modo_lleno:
  #primer tono de 100ms
  li a0,100
  jal t6,generar_tono
  #pausa de 100ms
  li a0,100
  jal t6,esperar_ms
  #segundo tono de 100ms
  li a0,100
  jal t6,generar_tono
  #pausa de 700ms
  li a0,700
  # 100 +100+100+700=1000ms
  jal t6,esperar_ms

siguiente_patron:
  #descontamos 1000ms del tiempo total y volvemos a repetir_patron
  addi s1,s1,-1000
  j repetir_patron

generar_tono:
  #cargamos la cantidad de ciclos de reloj por semiperiodo
  li t3,CICLOS_250US
  #caada milisegundo tiene cuatro semiperiodos
  slli t4,a0,2

alternar_buzzer:
  #ponemos el GPIO5 en alto (prendemos el buzzer)
  sw a3,0(a1)
  #leemos el valor del registro de contrl y estado CSR y lo copiams en un registro general
  #anotamos la hora de inicio del cronometro (t0)
  csrr t0,CSR_MPCCR

esperar_alto:
  csrr t1,CSR_MPCCR #leemoos la hora actual
  sub t2,t1,t0 #vemos cuando avanzó el cronometro desde t0
  bltu t2,t3,esperar_alto #si todavia no llego a 73 (250us)
  
  #ponemos el buzzer en bajo (apagamos el buzzer)
  sw a3,0(a2)
  #anotamos la nueva hora de inicio (t0)
  csrr t0,CSR_MPCCR

esperar_bajo:
  csrr t1,CSR_MPCCR
  sub t2,t1,t0
  bltu t2,t3,esperar_bajo #esperamos otros 250us

  #verificamos si terminamos el tono
  addi t4,t4,-2
  bnez t4,alternar_buzzer

  #aseguramos que el buzzer quede apagado
  sw a3,0(a2)
  jr t6

esperar_ms:
  li t3,CICLOS_1MS #meta: 160000 ciclos (1ms a 160MHz)

esperar_milisegundo:
  #guardamos el ciclo de inicio
  csrr t0,CSR_MPCCR

esperar_ciclos:
  csrr t1,CSR_MPCCR
  sub t2,t1,t0
  bltu t2,t3,esperar_ciclos #esperamos hasta completar 1ms
  
  #descontamos un milisegundo a los que faltan
  addi a0,a0,-1
  bnez a0,esperar_milisegundo
  jr t6


fin_buzzer:
  #apagamos el buzzer antes de regresar a C por si quedó prendido
  sw a3,0(a2)
  lw ra,12(sp) #recuperamos la direccion de retorno
  lw s0,8(sp) #recuperamos s0
  lw s1,4(sp) #recuperamos s1
  addi sp,sp,16 #devolvemos los 16 bytes de pila que pedimos
  ret #volvemos a C
