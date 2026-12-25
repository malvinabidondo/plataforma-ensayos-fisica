/*
 * borradorC1.c
 *
 * Created: 5/1/2025 10:46:17
 * Author : malvi
 */ 
#include <avr/io.h>
#include <avr/interrupt.h>
#include <string.h>
#include <stdio.h>
#include "JSON/json.h"
#include "UART/uart.h"
#include "MEDICIONES/MEDICIONES.h"

int main(void)
{
	UCSR0A=0; //pongo en 0 la usart para un modo normal
	UCSR0B=(1<<RXEN0)|(1<<TXEN0); //habilito recepcion y transmicion
	UCSR0C=(1<<UCSZ01)|(1<<UCSZ00); //8bit
	UBRR0=103; //velocidad
	//sei(); //habilita las interrupciones globales
	//modo normal (polling)
	TCCR1A=0; //modo normal y no se usa salidas
	TCCR1B=(1<<CS12); //preescaler de 256
	TCCR1C=0; //tammbien en 0 porque no vamos a forzar ninguna salida
	TIMSK1=0; //no se usa intrucciones, usamos modo polling
	TCNT1=3036; //valor de inicio de conteo
	
	char buffer[80]; // Se define un buffer de 80 caracteres
	
	char nombre1[] ="{\"integrante\":\"1\"}";
	char nombre2[] ="{\"integrante\":\"2\"}";
	char nombre3[] ="{\"integrante\":\"3\"}";
	
	char ensayo1[] ="{\"ensayo\":\"distancia\"}";
	char ensayo2[] ="{\"ensayo\":\"temperatura\"}";
	char ensayo3[] ="{\"ensayo\":\"peso\"}";
	char ensayo4[] ="{\"ensayo\":\"campo\"}";
	
	char integrante[]="integrante";
	char ensayo[]="ensayo";
	
	uart_printf("menu\r\n"); //aca armamos un menu para utilizar los sensores
	int contador=0;
	int a = 0;
	int trama_en_curso = 0;  // Flag para indicar si estamos en medio de una trama
	
	while(1) {
		// 1. Lógica del Timer (Siempre activa)
		if (TIFR1 & (1 << TOV1)) {
			contador++;         // El contador sigue acumulando pase lo que pase
			TIFR1 |= (1 << TOV1);
			TCNT1 = 3036;
		}
		
		// 2. Verificar timeout de 30 segundos SOLO si hay una trama en curso
		if (trama_en_curso && (contador >= 120)) {
			uart_printf("\r\ntimeout finalizado - trama incompleta\r\n");
			uart_printf("menu\r\n");  // Mostrar prompt nuevamente
			contador = 0;
			trama_en_curso = 0;  // Resetear la bandera de trama en curso
		}
		
		// 3. Verificar timeout de 60 segundos (siempre activo)
		if (!trama_en_curso && (contador >= 140)) {
			uart_printf("\r\ntimeout finalizado - sin actividad\r\n");
			uart_printf("menu\r\n");  // Mostrar prompt nuevamente
			contador = 0;
		}
		
		// 4. Lógica de recepción no bloqueante
		int resultado = uart_fgets_nonblocking(buffer, 80);
		
		if (resultado == 1) {
			// Línea completa recibida - Procesar comando
			uart_printf("\r\n");  // Nueva línea después del Enter
			
			contador = 0;  // Resetear contador
			trama_en_curso = 0;  // Trama completada, desactivar flag
			
			// Procesar el comando recibido
			a = HABILITACION(buffer);
			if(a == 1) {
				a = CLASIFICACION(integrante, ensayo, buffer);
				if (a == 2) {
					uart_printf("estoy en integrantes\r\n");
					INTEGRANTES(buffer, nombre1, nombre2, nombre3);
					uart_printf("la operacion fue realizada con exito\r\n");
					} else if (a == 3) {
					uart_printf("estoy en ensayo\r\n");
					ENSAYO(buffer, ensayo1, ensayo2, ensayo3, ensayo4);
					uart_printf("el buffer paso por aca\r\n");
					uart_printf("la operacion fue realizada con exito\r\n");
					} else {
					uart_printf("el buffer no esta habilitado, revisar el inicio y final\r\n");
				}
				} else {
				uart_printf("el buffer no esta habilitado, revisar el inicio y final\r\n");
			}
			
			// Mostrar prompt para el próximo comando
			uart_printf("menu\r\n");
		}
		else if (resultado == 0) {
			// Solo activamos el flag si hay datos, SIN HACER ECO
			if (UCSR0A & (1 << RXC0)) {
				trama_en_curso = 1;
				// EL ECO SE HACE EN uart_fgets_nonblocking, NO AQUÍ
			}
		}
		else if (resultado == -1) {
			// Error: buffer excedido
			uart_printf("\r\nError: linea demasiado larga\r\n");
			uart_printf("menu\r\n");  // Mostrar prompt nuevamente
			contador = 0;
			trama_en_curso = 0;  // Resetear en caso de error
		}
	}
}


//aca tendriamos que mandar el buffer para ser analizado por las distintas funciones
// funcion integrante
//funcion ensayo
//funcion ensayo-medicion
// funcion ensayo-medicion-tiempo
// funcion ¿?