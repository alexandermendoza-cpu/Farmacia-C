#ifndef VENTA_H
#define VENTA_H

#include "estructuras.h"

Venta* crearVenta(void);
void agregarDetalleVenta(Venta *venta, DetalleVenta *detalle);
void registrarVenta(Cliente *cliente, Venta *venta);
Venta* consultarVenta(Cliente *raizClientes, int numeroVenta);
void mostrarVenta(Venta *venta);
void liberarVenta(Venta *venta);

#endif // VENTA_H