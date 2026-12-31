#include "proveedor.h"
#include "utilidades.h"   

Proveedor* crearProveedor(void) {
	Proveedor *nuevo = (Proveedor*) malloc(sizeof(Proveedor));
    if (nuevo == NULL) return NULL;
	
	// Pedir los datos del nuevo proveedor y crear un nuevo nodo
    printf("\n---- Proveedor ----\n");
    leerCadena("RUC: ", nuevo->ruc, 20);
    leerCadena("Razon social: ", nuevo->razon_social, 80);
    leerCadena("Telefono: ", nuevo->telefono, 20);
    leerCadena("Correo: ", nuevo->correo, 80);

    nuevo->sig = NULL;
    return nuevo;
}


Proveedor* agregarProveedor(Proveedor *lista, Proveedor *nuevo) {
	if (nuevo == NULL) {
		return lista;
	}
	
	// Si la lista esta vacia, el nuevo nodo es el primero
	if (lista == NULL) {
		return nuevo;
	}
	
	// Se recorre hasta el ultimo nodo 
	Proveedor *actual = lista;
	while (actual->sig != NULL) {
		actual = actual->sig;
	}
	
	// Se enlaza el nuevo nodo al final de la lista
	actual->sig = nuevo;
	
	return lista;
}


Proveedor* buscarProveedor(Proveedor *lista, const char *ruc) {
	// Se recorre toda la lista para buscar a un proveedor con su RUC
	while (lista != NULL) {
        if (strcmp(lista->ruc, ruc) == 0) {
            return lista;   // encontrado
        }
        lista = lista->sig;
    }
    return NULL;   // no encontrado
}


Proveedor* eliminarProveedor(Proveedor *lista, const char *ruc) {
	Proveedor *actual = lista;
    Proveedor *anterior = NULL;

    // Buscar el nodo
    while (actual != NULL && strcmp(actual->ruc, ruc) != 0) {
        anterior = actual;
        actual = actual->sig;
    }

    // Si no se encontro
    if (actual == NULL) {
        return lista;
    }
	
	printf("Proveedor eliminado: %s (RUC: %s)\n", 
			actual->razon_social, actual->ruc);
	
    // Reenlazar la lista
    if (anterior == NULL) {
        lista = actual->sig; // Si el nodo era el primero
    } else {
        anterior->sig = actual->sig; //  Si estaba en medio o al final
    }

    free(actual);
    return lista;
}


void mostrarProveedores(Proveedor *lista) {
	if (lista == NULL) {
		printf("\nNo hay proveedores registrados.\n");
		return;
	}
	
	Proveedor *actual = lista;
	
	printf("\nPROVEEDORES\n");
	printf("+-----------------+--------------------------------+-----------------+--------------------------------+\n");
	printf("| %-15s | %-30s | %-15s | %-30s |\n", "RUC", "Razon Social", "Telefono", "Correo");
	printf("+-----------------+--------------------------------+-----------------+--------------------------------+\n");
	while (actual != NULL) {
	    printf("| %-15s | %-30s | %-15s | %-30s |\n",
	           actual->ruc, actual->razon_social, actual->telefono, actual->correo);
	    actual = actual->sig;
	}
	printf("+-----------------+--------------------------------+-----------------+--------------------------------+\n");
}


void liberarProveedores(Proveedor *lista) {
	Proveedor *actual = lista;
	Proveedor *siguiente;
	
    while (actual != NULL) {
        siguiente = actual->sig;
        free(actual);
        actual = siguiente;
    }
}