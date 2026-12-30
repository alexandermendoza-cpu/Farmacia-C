#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

#include "estructuras.h"

int reporteTop5Medicamentos(Cliente *raizClientes);
int reporteStockBajo(Medicamento *raizMedicamentos);
int reporteIngresosPorFecha(Cliente *raizClientes, const char *fechaInicio, const char *fechaFin);
int reporteLotesCaducadosYProximos(Medicamento *raizMedicamentos);

#endif // ESTADISTICAS_H