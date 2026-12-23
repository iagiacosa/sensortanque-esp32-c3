
# hacemos visible la etiqueta para el enlazador (linker)
.section .text
.global configurar_buzzer
.type configurar_buzzer, @function

# registros GPIO del ESP32-C3
.equ GPIO_OUT_W1TS_REG, 0x60004008 #set: registro para poner en 1 (alto)
.equ GPIO_OUT_W1TC_REG, 0x6000400C #clear: registro para poner en 0 (bajo)

# contador de ciclos del ESP32-C3
.equ CSR_MPCER, 0x7e0 #habilitar contador de rendimiento
.equ CSR_MPCMR, 0x7e1 #modo del contador (contar ciclos)
.equ CSR_MPCCR, 0x7e2 #registro de conteo de ciclos

# mascara del pin del buzzer (GPIO5)
.equ MASK_BUZZER, (1<<5) #0x20 -> GPIO5

# constantes de tiempo sabiendo que 1us=160 ciclos
.equ CICLOS_250US, 40000 #2 50*160=40000 ciclos
.equ CICLOS_1MS, 160000 # 1000*160=160000 ciclos

configurar_buzzer:
# guardamos los registros que vamos a utilizar
addi sp,sp,-16
sw ra,12(sp)
sw s0,8(sp)
sw s1,4(sp)
# guardamos los parametros recibidos desde C
mv s0,a0 #s0:modo recibido
mv s1,a1 #s1:duracion total en ms
# habilitamos y configuramos el contador de ciclos
li a1,1
csrw CSR_MPCER,a1
csrw CSR_MPCMR,a1
# cargamos las direcciones y mascara del GPIO
li a1,GPIO_OUT_W1TS_REG
li a2,GPIO_OUT_W1TC_REG
li a3,MASK_BUZZER

sw a3,0(a2) # aseguramos que el buzzer comience apagado

repetir_patron:
# verificamos si ya cumplimos el tiempo total s1<=0
blez s1,fin_buzzer
# evaluamos el modo recibido
li t0,0
beq s0,t0,modo_normal
li t0,1
beq s0,t0,modo_bajo
li t0,2
beq s0,t0,modo_lleno
j fin_buzzer


modo_normal:
# el buzzer permanece apagado durante 1 segundo
li a0,1000
jal t6,esperar_ms
j siguiente_patron


modo_bajo:
# generamos un tono de 150ms
li a0,150
jal t6,generar_tono
# esperamos 850ms con el buzzer apagado
li a0,850
jal t6,esperar_ms
j siguiente_patron

modo_lleno:
# primer tono de 100ms
li a0,100
jal t6,generar_tono
# pausa de 100ms
li a0,100
jal t6,esperar_ms
# segundo tono de 100ms
li a0,100
jal t6,generar_tono
# pausa de 700ms
li a0,700
jal t6,esperar_ms

siguiente_patron:
# descontamos 1000ms del tiempo total
addi s1,s1,-1000
j repetir_patron

generar_tono:
# cargamos la cantidad de ciclos de reloj por semiperiodo
li t3,CICLOS_250US
# cada milisegundo tiene cuatro semiperiodos
slli t4,a0,2

alternar_buzzer:
# ponemos el buzzer en alto
sw a3,0(a1)
# guardamos el ciclo de inicio
csrr t0,CSR_MPCCR

esperar_alto:
csrr t1,CSR_MPCCR
sub t2,t1,t0
bltu t2,t3,esperar_alto
# ponemos el buzzer en bajo
sw a3,0(a2)
# guardamos el ciclo de inicio
csrr t0,CSR_MPCCR

esperar_bajo:
csrr t1,CSR_MPCCR
sub t2,t1,t0
bltu t2,t3,esperar_bajo

# verificamos si terminamos el tono
addi t4,t4,-2
bnez t4,alternar_buzzer

# aseguramos que el buzzer quede apagado
sw a3,0(a2)

jr t6


esperar_ms:
li t3,CICLOS_1MS

esperar_milisegundo:
# guardamos el ciclo de inicio
csrr t0,CSR_MPCCR

esperar_ciclos:
csrr t1,CSR_MPCCR
sub t2,t1,t0
bltu t2,t3,esperar_ciclos

# descontamos un milisegundo
addi a0,a0,-1
bnez a0,esperar_milisegundo
jr t6


fin_buzzer:
# apagamos el buzzer antes de regresar a C
sw a3,0(a2)

# restauramos los registros guardados
lw ra,12(sp)
lw s0,8(sp)
lw s1,4(sp)
addi sp,sp,16
ret
