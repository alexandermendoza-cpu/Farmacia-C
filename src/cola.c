#include "../include/cola.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

//Crea una cola para los turnos 
ColaTurnos* crearCola(void){
    ColaTurnos *nueva_cola =(ColaTurnos *)malloc(sizeof(ColaTurnos));
    
    if (nueva_cola == NULL) { 
        printf("Error al asignar la memoria!\n");
        return NULL;
    }
    
    nueva_cola->final = NULL;
	nueva_cola->frente = NULL;
    
	return nueva_cola;
}

//Inserta un turno al final de la cola FIFO, ignora punteros nulos
void encolarTurno(ColaTurnos *cola, Turno *nuevo){
	if(cola == NULL || nuevo == NULL){
		return;
	}
	
	nuevo->sig = NULL;//nos aseguramos que nuevo no arrastre memoria basura o enlace viejo
	
	//si cola esta vacia entonces apuntamos a nuevo
	if(cola->frente == NULL){
		if(cola->final != NULL){
			printf("Advertencia: cola desincronizada, reparando final...\n");
		}
		cola->frente = nuevo;
		cola->final = nuevo;
	}else{//sino, entonces tiene elementos por lo que actualizamos el final
		cola->final->sig = nuevo;
		cola->final = nuevo;
	}
}

//Retorna el siguiente turno a atender(frente) sin desencolarlo
Turno* verSiguienteTurno(ColaTurnos *cola){
	if(cola==NULL){
		return NULL;
	}
	return cola->frente;
}

//Retorna el primer turno de la cola (FIFO)
Turno* atenderTurno(ColaTurnos *cola){
	if(cola == NULL  || cola->frente == NULL){//no hay nada que atender
		return NULL;
	}
	
	Turno *atendido = cola->frente;//guarda el nodo a sacar
	
	cola->frente = atendido->sig;//avanzamos en la cola
	
	if(cola->frente == NULL){//si la cola queda vacia actualizamos final
		cola->final = NULL;
	}
	
	atendido->sig = NULL;//aislamos el nodo para que no apunte a la cola
	
	return atendido;
}

//Muestra los turnos en espera en orden FIFO sin modificar la cola
void mostrarCola(ColaTurnos *cola){
	if(cola==NULL || cola->frente==NULL){
		printf("No hay turnos en espera por el momento\n");
		return;
	}
	
	Turno *actual = cola->frente;
	
	printf("\n\tLISTAS DE TURNOS\n");
	while(actual != NULL){
		printf("%-6s #%-4d| %-6s %-10.10s | ", 
				"Turno:", actual->numero_turno, 
				"Fecha:",actual->fecha);
				
		if(actual->cliente != NULL){
			printf("%s %-10.10s - %-10.10s\n",
				"Cliente:", actual->cliente->cedula, actual->cliente->nombre_completo);
		}else{
			printf("Cliente: N/A\n");
		}			
		actual=actual->sig;
	}
}

//Libera todos los nodos Turno de la cola sin tocar los Clientes del ABB
void liberarCola(ColaTurnos *cola){ 
    if (cola == NULL){
        return;
    }
    
    while(cola->frente != NULL){//recorremos la cola y eliminamos cada turno
    	Turno *actual = cola->frente;
    	cola->frente = actual->sig;
		free(actual);	
	}
	
	cola->final=NULL;//sincronizamos el final
}

