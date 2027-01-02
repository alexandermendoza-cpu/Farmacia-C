#include "../include/venta.h"
#include "../include/lote.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

// Inicializa una venta vacia en el heap (campos en 0/NULL por calloc)
Venta* crearVenta(void) {
    Venta *nueva = (Venta *)calloc(1, sizeof(Venta));
    if (nueva == NULL) {
        printf("Error al asignar memoria para Venta.\n");
        return NULL;
    }
    return nueva;
}

/* Crea un nodo DetalleVenta con precio congelado al momento de la compra
   Retorna NULL si el medicamento es invalido, la cantidad a vender es <= 0 o falla calloc
   lote y sig quedan en NULL; lote se asigna al descontar stock en registrarVenta */
DetalleVenta* crearDetalleVenta(Medicamento *med, int cantidad) {
    if (med == NULL || cantidad <= 0) {
        return NULL; // evita resultados invalidos o fugas futuras
    }

    DetalleVenta *detalle = (DetalleVenta *)calloc(1, sizeof(DetalleVenta));
    if (detalle == NULL) {
        printf("Error al asignar memoria para DetalleVenta.\n");
        return NULL;
    }

    detalle->medicamento = med; // guarda la referencia del medicamento
    detalle->cantidad = cantidad;
    detalle->precio_unitario = med->precio_unitario; // congela el precio del medicamento al momento de la compra

    return detalle;
}

/* Valida que haya detalles, verifica stock disponible en raizMedicamentos/Lote
   antes de cambiar el estado real de los datos
   o deshacer cambios si falta stock,
   asigna venta->cliente = cliente, numero y fecha (si aún está vacia),
   y apila venta en LIFO sobre el historial del cliente */

static int contador_ventas = 1; // static para que solo se utilice en este modulo(ventas.c)

// Auxiliar interna: verifica que un puntero Medicamento exista dentro del ABB
static int medicamentoEnArbol(Medicamento *raiz, Medicamento *objetivo) {
    if (raiz == NULL || objetivo == NULL) {
        return 0;
    }
    if (raiz == objetivo) {
        return 1;
    }
    if (objetivo->codigo < raiz->codigo) {
        return medicamentoEnArbol(raiz->izq, objetivo);
    }
    return medicamentoEnArbol(raiz->der, objetivo);
}

// Agrega un DetalleVenta al final de la lista ligada y actualiza venta->total
void agregarDetalleVenta(Venta *venta, DetalleVenta *detalle) {
    if (venta == NULL || detalle == NULL || detalle->medicamento == NULL || detalle->cantidad <= 0) {
        return;
    }

    detalle->sig = NULL;

    if (venta->detalle == NULL) {
        venta->detalle = detalle;
    } else {
        DetalleVenta *actual = venta->detalle;
        while (actual->sig != NULL) {
            actual = actual->sig;
        }
        actual->sig = detalle;
    }

    venta->total += detalle->cantidad * detalle->precio_unitario;
}

/* Valida activo, su pertenencia al ABB y que stock no este caducado (FEFO: First expired first out) antes de descontar
   Completa numero/fecha si faltan, vincula cliente y apila en LIFO */
int registrarVenta(Cliente *cliente, Venta *venta, Medicamento *raizMedicamentos) {
    if (cliente == NULL || venta == NULL || venta->detalle == NULL) {
        return 0;
    }

    // 1. Validacion previa (todo o nada): no cambia nada si algun detalle falla
    DetalleVenta *det = venta->detalle;
    float totalCalculado = 0.0f;
    while (det != NULL) {
        Medicamento *med = det->medicamento;
        if (med == NULL || det->cantidad <= 0 || med->activo == 0) {
            return 0;
        }
        if (raizMedicamentos != NULL && !medicamentoEnArbol(raizMedicamentos, med)) {
            return 0;
        }
        if (stockTotalNoCaducado(med) < det->cantidad) {
            return 0;
        }
        totalCalculado += det->cantidad * det->precio_unitario;
        det = det->sig;
    }

    // 2. Descuento de stock por lotes no caducados (FEFO)
    det = venta->detalle;
    while (det != NULL) {
        Medicamento *med = det->medicamento;
        Lote *loteReferencia = NULL;

        // Toma el primer lote no caducado con stock como referencia en DetalleVenta
        Lote *actual = med->lotes;
        while (actual != NULL) {
            if (loteCaducado(actual) == 0 && actual->cantidad_disponible > 0) {
                loteReferencia = actual;
                break;
            }
            actual = actual->sig;
        }

        if (!descontarStock(med, det->cantidad)) {
            return 0;
        }
        det->lote = loteReferencia;
        det = det->sig;
    }

    // 3. Completa datos y apila (LIFO) en el historial del cliente
    // Asigna un id automatico que sume de uno en uno si la venta aun no tiene numero valido
    if (venta->numero <= 0) {
        venta->numero = contador_ventas++;
    } else if (venta->numero >= contador_ventas) {
        contador_ventas = venta->numero + 1;
    }

    // Coloca una fecha por defecto solo si el campo esta vacio
    if (venta->fecha[0] == '\0') {
        strncpy(venta->fecha, "01/01/2027", sizeof(venta->fecha) - 1);
        venta->fecha[sizeof(venta->fecha) - 1] = '\0';
    }

    venta->total = totalCalculado;
    venta->cliente = cliente;

    // Inserta al inicio (LIFO) para que el historial quede de la venta mas reciente a la mas antigua
    venta->sig = cliente->tope_historial;
    cliente->tope_historial = venta;

    return 1;
}

// Busca una venta por numero en el historial LIFO de un cliente
static Venta* buscarVenta(Cliente *cliente, int numeroVenta) {
    if (cliente == NULL || numeroVenta <= 0) {
        return NULL;
    }

    Venta *actual = cliente->tope_historial;
    while (actual != NULL) {
        if (actual->numero == numeroVenta) {
            return actual;
        }
        actual = actual->sig;
    }
    return NULL;
}

/* Busca y devuelve una venta por su numero recorriendo el ABB de clientes
   y revisando en cada nodo su historial LIFO (reutiliza buscarVenta). */
Venta* consultarVenta(Cliente *raizClientes, int numeroVenta) {
    if (raizClientes == NULL || numeroVenta <= 0) {
        return NULL;
    }

    Venta *encontrada = buscarVenta(raizClientes, numeroVenta);
    if (encontrada != NULL) {
        return encontrada;
    }

    encontrada = consultarVenta(raizClientes->izq, numeroVenta);
    if (encontrada != NULL) {
        return encontrada;
    }

    return consultarVenta(raizClientes->der, numeroVenta);
}

// Imprime cabecera y lista de detalles de una venta.
void mostrarVenta(Venta *venta) {
    if (venta == NULL) {
        printf("\nVenta no encontrada.\n");
        return;
    }

    printf("\n=== Venta #%d | Fecha: %s ===\n", venta->numero, venta->fecha);
    if (venta->cliente != NULL) {
        printf("Cliente: %s\n", venta->cliente->nombre_completo);
    }

    DetalleVenta *det = venta->detalle;
    while (det != NULL) {
        const char *codLote = (det->lote != NULL) ? det->lote->codigo_lote : "N/A";
        const char *nombreMed = (det->medicamento != NULL) ? det->medicamento->nombre_comercial : "Desconocido";
        printf("  - %s | Lote ref: %s | Cant: %d | P.Unit: %.2f\n",
               nombreMed, codLote, det->cantidad, det->precio_unitario);
        det = det->sig;
    }
    printf("Total: %.2f\n", venta->total);
}

// Libera los nodos DetalleVenta y luego el nodo Venta (no libera Medicamento ni Lote)
void liberarVenta(Venta *venta) {
    if (venta == NULL) {
        return;
    }

    DetalleVenta *actual = venta->detalle;
    while (actual != NULL) {
        DetalleVenta *sig = actual->sig;
        free(actual);
        actual = sig;
    }
    free(venta);
}