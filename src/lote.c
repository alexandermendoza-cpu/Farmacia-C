#include "lote.h"
#include "utilidades.h"

Lote* crearLote(void) {
	Lote *nuevo = (Lote*) malloc(sizeof(Lote));
    if (nuevo == NULL) return NULL;
	
	// Se pide los datos del nuevo lote
    printf("\n---- Nuevo Lote ----\n");
    leerCadena("Codigo de lote: ", nuevo->codigo_lote, 25);
    
	// Se valida que la fecha ingresada sea valida
	do {
        leerCadena("Fecha caducidad (DD/MM/AAAA): ", nuevo->fecha_caducidad, 11);
    } while (!validarFecha(nuevo->fecha_caducidad));
    
    nuevo->cantidad_disponible = leerEntero("Cantidad disponible: ");
    nuevo->proveedor = NULL;
    nuevo->sig = NULL;
    return nuevo;
}


void agregarLote(Medicamento *med, Lote *nuevo) {
    if (med == NULL || nuevo == NULL) return;

    // Si la lista de lotes esta vacia, el nuevo es el primero
    if (med->lotes == NULL) {
        med->lotes = nuevo;
        return;
    }

    // Se recorre hasta el ultimo lote
    Lote *actual = med->lotes;
    while (actual->sig != NULL) {
        actual = actual->sig;
    }

    // Se enlaza el nuevo lote al final
    actual->sig = nuevo;
}


Lote* buscarLote(Medicamento *med, const char *codigoLote) {
    if (med == NULL) return NULL;
	
    Lote *actual = med->lotes;
    while (actual != NULL) {
        if (strcmp(actual->codigo_lote, codigoLote) == 0) {
            return actual;   // encontrado (devuelve el Lote*)
        }
        actual = actual->sig;
    }
    return NULL;   // no encontrado
}


int stockTotalNoCaducado(Medicamento *med) {
    if (med == NULL) {
        return 0;
    }

    Lote *actual = med->lotes;
    int total = 0;

    // Se recorre toda la lista de lotes del medicamento
    while (actual != NULL) {
        // Si el lote no esta caducado, se suma su cantidad disponible
        if (loteCaducado(actual) == 0) {
            total = total + actual->cantidad_disponible;
        }
        actual = actual->sig;
    }

    // Se retorna el stock total de lotes no caducados
    return total;
}


int descontarStock(Medicamento *med, int cantidad) {
    if (med == NULL || cantidad <= 0) {
        return 0;
    }

    // Se verifica que exista stock no caducado suficiente
    if (stockTotalNoCaducado(med) < cantidad) {
        return 0;
    }

    // Unidades que faltan por descontar
    int restante = cantidad;
	
	// Se repite mientras falten unidades por descontar
    // Un solo lote puede no tener la cantidad completa, si se agota, se busca el siguiente lote
    while (restante > 0) {
        // Se busca el lote no caducado con cantidad disponible mayor a cero
        // y con la fecha de caducidad mas proxima
        Lote *mejor = NULL;
        Lote *actual = med->lotes;
        while (actual != NULL) {
            if (loteCaducado(actual) == 0 && actual->cantidad_disponible > 0) {
                if (mejor == NULL || compararFechas(actual->fecha_caducidad, mejor->fecha_caducidad) < 0) {
                    mejor = actual;
                }
            }
            actual = actual->sig;
        }

        // Si no se encontro un lote disponible, se retorna error
        if (mejor == NULL) {
            return 0;
        }

        // Se calcula cuanto se puede descontar de este lote
        int aDescontar;
        if (restante < mejor->cantidad_disponible) {
            aDescontar = restante;
        } else {
            aDescontar = mejor->cantidad_disponible;
        }

        // Se aplica el descuento en el lote y se actualiza lo restante
        mejor->cantidad_disponible -= aDescontar;
        restante -= aDescontar;
    }

    return 1;
}


int loteCaducado(Lote *lote) {
    if (lote == NULL) return 0;
    // Se calculan los dias hasta la caducidad respecto a la fecha actual
    // Si el resultado es negativo, el lote ya caduco
    return diasHastaCaducidad(lote->fecha_caducidad) < 0;
}


int loteProximoCaducar(Lote *lote) {
    if (lote == NULL) return 0;
    // Se obtienen los dias restantes hasta la fecha de caducidad
    int dias = diasHastaCaducidad(lote->fecha_caducidad);
    // Se considera proximo a caducar si faltan entre 0 y 30 dias
    return (dias >= 0 && dias <= DIAS_PROXIMO_CADUCAR);
}


void mostrarLotes(Medicamento *med) {
    if (med == NULL || med->lotes == NULL) {
        printf("\nNo hay lotes registrados para este medicamento.\n");
        return;
    }

    Lote *actual = med->lotes;

    printf("\nLOTES DEL MEDICAMENTO: %s\n", med->nombre_comercial);
    printf("+-----------------+-----------------+----------+-----------------+\n");
    printf("| %-15s | %-15s | %-8s | %-15s |\n", "Codigo Lote", "Caducidad", "Cantidad", "Proveedor (RUC)");
    printf("+-----------------+-----------------+----------+-----------------+\n");

    while (actual != NULL) {
        printf("| %-15s | %-15s | %-8d | %-15s |\n",
               actual->codigo_lote,
               actual->fecha_caducidad,
               actual->cantidad_disponible,
               actual->proveedor->ruc);

        actual = actual->sig;
    }

    printf("+-----------------+-----------------+----------+-----------------+\n");
}


void liberarLotes(Lote *lotes) {
    Lote *actual = lotes;
    Lote *siguiente;

    while (actual != NULL) {
        siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }
}