/*
 * json.h
 * DEFINIR PARAMETROS 
 * Created: 8/1/2025 11:05:35
 *  Author: malvi
 */ 

#ifndef JSON_H_
#define JSON_H_

#include <avr/io.h>
#include <avr/interrupt.h>
#include <string.h>
#include <stdio.h>
int a;

//definimos las funciones y los parametros/valores que le vamos a pasar
int INTEGRANTES (char *buffer, char *nombre1, char *nombre2, char *nombre3);
int HABILITACION (char *buffer);
int ENSAYO (char *buffer, char *ensayo1, char *ensayo2, char *ensayo3, char *ensayo4);
int CLASIFICACION(char *integrante, char *ensayo,char *buffer);




#endif