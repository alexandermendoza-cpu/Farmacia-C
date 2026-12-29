#ifndef PROVEEDOR_H
#define PROVEEDOR_H

#include "estructuras.h"

Proveedor* crearProveedor(void);
Proveedor* agregarProveedor(Proveedor *lista, Proveedor *nuevo);
Proveedor* buscarProveedor(Proveedor *lista, const char *ruc);
Proveedor* eliminarProveedor(Proveedor *lista, const char *ruc);
void mostrarProveedores(Proveedor *lista);
void liberarProveedores(Proveedor *lista);

#endif // PROVEEDOR_H