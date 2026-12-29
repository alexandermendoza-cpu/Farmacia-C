#ifndef CLIENTE_H
#define CLIENTE_H

#include "estructuras.h"

Cliente* crearCliente(void);
Cliente* insertarCliente(Cliente *raiz, Cliente *nuevo);
Cliente* buscarCliente(Cliente *raiz, const char *cedula);
Cliente* eliminarCliente(Cliente *raiz, const char *cedula);
void mostrarClientes(Cliente *raiz);
void mostrarUnCliente(Cliente *c);
void liberarClientes(Cliente *raiz);

// Pila de historial (LIFO)
void apilarVenta(Cliente *c, Venta *v);
void mostrarHistorial(Cliente *c);
void liberarHistorial(Cliente *c);

#endif // CLIENTE_H