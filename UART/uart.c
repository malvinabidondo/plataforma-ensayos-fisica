/*
 * uart.c
 * Procesamiento de la uart 
 * Created: 20/2/2025 11:19:11
 *  Author: malvi
 */ 
#include "uart.h"
#include <string.h>
#include <stdio.h>

// Función para recibir un carácter desde el UART
char uart_receive() {
	// Esperar hasta que se reciba un dato
	char data;
	while (!(UCSR0A & (1 << RXC0)));
	data = UDR0;
	return data;
}

// Función para enviar un carácter a través del UART
void uart_transmit(char data) {
	// Esperar hasta que el buffer de transmisión esté vacío
	while (!(UCSR0A & (1 << UDRE0)));
	UDR0 = data;  // Enviar el dato
}

// Función original (bloqueante) - mantenida por compatibilidad
void uart_fgets(char *buffer, uint8_t max_length) {
	uint8_t index = 0;
	char received_char;

	while (index < max_length - 1) {
		received_char = uart_receive();  // Leer un carácter del puerto serie

		if (received_char == '\r') {
			break;  // Salir del bucle si se detecta un salto de línea
		}
		
		// Hacer eco del carácter recibido
		uart_transmit(received_char);

		buffer[index++] = received_char;  // Almacenar el carácter en el buffer
	}

	buffer[index] = '\0';  // Añadir el carácter nulo para terminar la cadena
}

// Función no bloqueante para leer una línea desde el UART con ECO INTEGRADO
// Retorna:
//   1 - cuando se completó una línea (recibió '\r')
//   0 - cuando aún no se completa la línea
//  -1 - cuando se excede el tamaño máximo del buffer
int uart_fgets_nonblocking(char *buffer, uint8_t max_length) {
	static uint8_t index = 0;  // Índice estático para mantener el estado entre llamadas
	static uint8_t receiving = 0;  // Flag para saber si estamos en medio de una recepción
	char received_char;
	
	// Si no hay datos disponibles, salimos inmediatamente
	if (!(UCSR0A & (1 << RXC0))) {
		return 0;  // Aún no se completa la línea
	}
	
	// Leer el carácter disponible
	received_char = UDR0;
	
	// Si es el primer carácter, marcamos que estamos recibiendo
	if (!receiving) {
		receiving = 1;
		index = 0;
	}
	
	// Verificar si es el carácter de terminación (Enter)
	if (received_char == '\r' || received_char == '\n') {
		buffer[index] = '\0';  // Terminar la cadena
		receiving = 0;  // Resetear el estado
		index = 0;
		return 1;  // Línea completa
	}
	
	// Manejar tecla de retroceso (backspace)
	if (received_char == '\b' || received_char == 127) {  // 127 es DEL en algunas terminales
		if (index > 0) {
			index--;  // Decrementar el índice
			// Enviar secuencia de borrado: backspace + espacio + backspace
			uart_transmit('\b');
			uart_transmit(' ');
			uart_transmit('\b');
		}
		return 0;  // Línea en progreso
	}
	
	// Carácter normal - hacer eco
	uart_transmit(received_char);
	
	// Verificar que no excedamos el tamaño del buffer
	if (index < max_length - 1) {
		buffer[index++] = received_char;  // Almacenar el carácter
		return 0;  // Línea en progreso
		} else {
		// Buffer lleno sin encontrar Enter
		// Enviar indicación de buffer lleno (opcional)
		uart_printf("\r\n!BUFFER LLENO!\r\n");
		buffer[max_length - 1] = '\0';  // Terminar la cadena
		receiving = 0;  // Resetear el estado
		index = 0;
		return -1;  // Error: buffer excedido
	}
}

// Función para enviar una cadena a través del UART
void uart_printf(const char *str) {
	while (*str) {
		uart_transmit(*str++);
	}
}