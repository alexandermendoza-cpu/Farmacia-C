#ifndef COLA_H
#define COLA_H

#include "estructuras.h"

ColaTurnos* crearCola(void);
void encolarTurno(ColaTurnos *cola, Turno *nuevo);
Turno* verSiguienteTurno(ColaTurnos *cola);
Turno* atenderTurno(ColaTurnos *cola);
void mostrarCola(ColaTurnos *cola);
void liberarCola(ColaTurnos *cola);

#endif // COLA_H