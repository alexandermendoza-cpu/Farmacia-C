#ifndef MEDICAMENTO_H
#define MEDICAMENTO_H

#include "estructuras.h"

Medicamento* crearMedicamento(void);
Medicamento* insertarMedicamento(Medicamento *raiz, Medicamento *nuevo);
Medicamento* buscarMedicamento(Medicamento *raiz, int codigo);
Medicamento* eliminarMedicamento(Medicamento *raiz, int codigo, Cliente *raizClientes);
void mostrarMedicamentos(Medicamento *raiz);
void mostrarUnMedicamento(Medicamento *med);
void liberarMedicamentos(Medicamento *raiz);
int tieneReferencias(Medicamento *med, Cliente *raizClientes);

#endif // MEDICAMENTO_H