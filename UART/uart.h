/*
 * uart.h
 * aca declaramos las funciones usadas en el .h
 * Created: 20/2/2025 11:18:54
 *  Author: malvi
 */ 


#ifndef UART_H_
#define UART_H_

#include <avr/io.h>
#include <avr/interrupt.h>
#include <string.h>
#include <stdio.h>

char uart_receive();
void uart_transmit(char data);
void uart_fgets(char *buffer, uint8_t max_length);
void uart_printf(const char *str);
int uart_fgets_nonblocking(char *buffer, uint8_t max_length);  // Nueva función

#endif /* UART_H_ */