#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// --- Manejo de fechas (formato "DD/MM/AAAA") ---
int validarFecha(const char *fecha);
void obtenerFechaActual(char *buffer);
int fechaADias(const char *fecha);
int compararFechas(const char *f1, const char *f2);
int diasHastaCaducidad(const char *fechaCaducidad);

// --- Auxiliares de entrada/salida ---
void limpiarBuffer(void);
void leerCadena(const char *mensaje, char *buffer, int tam);
int leerEntero(const char *mensaje);
float leerFloat(const char *mensaje);
void pausar(void);
void limpiarPantalla(void);

#endif // UTILIDADES_H