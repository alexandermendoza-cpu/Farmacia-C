#ifndef RESERVA_H
#define RESERVA_H

#include "estructuras.h"

Reserva* crearReserva(void);
void agregarReserva(Cliente *cliente, Reserva *nueva);
Reserva* buscarReserva(Cliente *cliente, int codigo);
int cancelarReserva(Cliente *cliente, int codigo);
int concretarReserva(Cliente *cliente, Reserva *reserva,
                     Medicamento *raizMedicamentos, int *siguienteNumeroVenta);
void mostrarReservas(Cliente *cliente);
void liberarReservas(Cliente *cliente);

#endif // RESERVA_H