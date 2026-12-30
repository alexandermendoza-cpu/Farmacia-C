#ifndef VENTA_H
#define VENTA_H

#include "estructuras.h"

Venta* crearVenta(void);
DetalleVenta* crearDetalleVenta(Medicamento *med, int cantidad);
void agregarDetalleVenta(Venta *venta, DetalleVenta *detalle);
int registrarVenta(Cliente *cliente, Venta *venta, Medicamento *raizMedicamentos);
Venta* consultarVenta(Cliente *raizClientes, int numeroVenta);
void mostrarVenta(Venta *venta);
void liberarVenta(Venta *venta);

#endif // VENTA_H