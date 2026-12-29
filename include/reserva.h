#ifndef RESERVA_H
#define RESERVA_H

#include "estructuras.h"

Reserva* crearReserva(void);
void agregarReserva(Cliente *cliente, Reserva *nueva);
Reserva* buscarReserva(Cliente *cliente, int codigo);
void cancelarReserva(Cliente *cliente, int codigo);
void concretarReserva(Cliente *cliente, Reserva *reserva);
void mostrarReservas(Cliente *cliente);
void liberarReservas(Cliente *cliente);

#endif // RESERVA_H