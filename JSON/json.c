/*
 * json.c
 * REALIZA LA EJECUCION DEL PROGRAMA Y ESTRUCTURA
 * Created: 8/1/2025 11:05:54
 *  Author: malvi
 */ 

#include "json.h"
#include <string.h>
#include <stdio.h>
#include "../uart/uart.h"


//donde hacemos las funciones, que busque determinado json y que reponda con la opcio correspondiente 

int INTEGRANTES(char *buffer, char *nombre1, char *nombre2, char *nombre3){
	if (strstr(buffer, nombre1)){
		uart_printf("\"nombre\":\"alejo\"\n");
		a=1;
		} else if (strstr(buffer, nombre2)){
		uart_printf("\"nombre\":\"malvi\"\n");
		a=1;
		} else if (strstr(buffer, nombre3)) {
	     uart_printf("\"nombre\":\"FC eduardo\"\n");
		 a=1;
		} else {
			a=0;
		}
		return a;
	}
		
		//pregunta por los primeros y ultimos caracteres para sabes si esta habilitado
		//CONSULTA: si la habilitacion falla, como hacer que finalice el programa?
int HABILITACION( char *buffer){
	int longitud = strlen(buffer); //encunetra la longitud y la guarda 
	if (buffer[0] == '@' && buffer[1] == '{') {
		if (buffer[longitud - 1] == '#' && buffer[longitud - 2] == '}') {
			uart_printf("el buffer esta habilitado\r\n");
			a=1;
		} else {
		uart_printf("seleccion incorrecta, para el funcionamiento del programa inicie con '@{' y finalice con '}# \r\n" );
			a=0;
	} 

		}
			return a;
		}	
	
//funciona igual que de integrates, busca json y va contestando dependiendo la seleccion. 
int ENSAYO(char *buffer, char *ensayo1, char *ensayo2, char *ensayo3,char *ensayo4){
	if (strstr(buffer, ensayo1)){
		uart_printf("\"ensayo seleccionado\":\"DISTANCIA\"\n \r\n");
		a=1;
		} else if (strstr(buffer, ensayo2)){
		uart_printf("\"ensayo seleccionado\":\"temperatura\"\n \r\n");
		a =1;
		} else if (strstr(buffer, ensayo3)) {
		uart_printf("\"ensayo seleccionado\":\"peso\"\n \r\n");
		a=1;
		} else if (strstr(buffer, ensayo4)) {
		uart_printf("\"ensayo seleccionado\":\"campo\"\n \r\n");
		a=1;
		{
	}
		}else{
			a=0;
			
		}
		return a;

}

int CLASIFICACION(char *integrante, char *ensayo,char *buffer){
	if (strstr(buffer, integrante)){
		a=2;
		} else if (strstr(buffer, ensayo)){
		a=3;
		} else {
		a=0;
	}
	return a;
}

	
