#ifndef LOTE_H
#define LOTE_H

#include "estructuras.h"

Lote* crearLote(void);
void agregarLote(Medicamento *med, Lote *nuevo);
Lote* buscarLote(Medicamento *med, const char *codigoLote);
int stockTotalNoCaducado(Medicamento *med);
int descontarStock(Medicamento *med, int cantidad);
int loteCaducado(Lote *lote);
int loteProximoCaducar(Lote *lote);
void mostrarLotes(Medicamento *med);
void liberarLotes(Lote *lotes);

#endif // LOTE_H