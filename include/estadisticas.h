#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

#include "estructuras.h"

void reporteTop5Medicamentos(Cliente *raizClientes);
void reporteStockBajo(Medicamento *raizMedicamentos);
void reporteIngresosPorFecha(Cliente *raizClientes, const char *fechaInicio, const char *fechaFin);
void reporteLotesCaducadosYProximos(Medicamento *raizMedicamentos);

#endif // ESTADISTICAS_H