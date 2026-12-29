#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

// ============================================================
// CONSTANTES GLOBALES
// ============================================================
#define STOCK_MINIMO 10
#define DIAS_PROXIMO_CADUCAR 30
#define MAX_FECHA 11
#define MAX_CEDULA 15
#define MAX_NOMBRE 80
#define MAX_DIRECCION 100
#define MAX_TELEFONO 20
#define MAX_CORREO 80
#define MAX_CODIGO 25

// ============================================================
// ESTRUCTURAS
// ============================================================

// --- Proveedor (lista ligada) ---
typedef struct Proveedor {
    char ruc[20];
    char razon_social[80];
    char telefono[20];
    char correo[80];
    struct Proveedor *sig;
} Proveedor;

// --- Lote (lista ligada dentro de Medicamento) ---
typedef struct Lote {
    char codigo_lote[25];
    char fecha_caducidad[11];   // Formato: "DD/MM/AAAA"
    int cantidad_disponible;
    Proveedor *proveedor;       // Referencia al proveedor
    struct Lote *sig;
} Lote;

// --- Medicamento (ABB) ---
typedef struct Medicamento {
    int codigo;
    char nombre_comercial[80];
    char principio_activo[80];
    char presentacion[50];
    float precio_unitario;
    int activo;                 // 1 = activo, 0 = inactivo
    Lote *lotes;                // Lista ligada de lotes
    struct Medicamento *izq;
    struct Medicamento *der;
} Medicamento;

// --- DetalleReserva (lista ligada dentro de Reserva) ---
typedef struct DetalleReserva {
    Medicamento *medicamento;   // Referencia al medicamento
    int cantidad;
    struct DetalleReserva *sig;
} DetalleReserva;

// --- Reserva (lista ligada dentro de Cliente) ---
typedef struct Reserva {
    int codigo;
    char fecha[11];             // Formato: "DD/MM/AAAA"
    DetalleReserva *items;      // Lista ligada de medicamentos
    struct Reserva *sig;
} Reserva;

// --- DetalleVenta (lista ligada dentro de Venta) ---
typedef struct DetalleVenta {
    Medicamento *medicamento;   // Referencia al medicamento
    Lote *lote;                 // Lote del que se descontó stock
    int cantidad;
    float precio_unitario;
    struct DetalleVenta *sig;
} DetalleVenta;

// --- Venta (pila LIFO en Cliente) ---
typedef struct Venta {
    int numero;
    char fecha[11];             // Formato: "DD/MM/AAAA"
    struct Cliente *cliente;    // Referencia al cliente
    DetalleVenta *detalle;      // Lista ligada de detalles
    float total;
    struct Venta *sig;          // Enlace para la pila (LIFO)
} Venta;

// --- Cliente (ABB) ---
typedef struct Cliente {
    char cedula[15];
    char nombre_completo[80];
    char direccion[100];
    char telefono[20];
    char correo[80];
    int activo;                 // 1 = activo, 0 = inactivo
    Venta *tope_historial;      // Pila LIFO de ventas (última compra arriba)
    Reserva *reservas;          // Lista ligada de reservas
    struct Cliente *izq;
    struct Cliente *der;
} Cliente;

// --- Turno (nodo de la cola FIFO) ---
typedef struct Turno {
    int numero_turno;
    char fecha[11];             // Formato: "DD/MM/AAAA"
    Cliente *cliente;           // Referencia al cliente
    struct Turno *sig;
} Turno;

// --- ColaTurnos (FIFO) ---
typedef struct ColaTurnos {
    Turno *frente;              // Primer turno a atender
    Turno *final;               // Último turno encolado
} ColaTurnos;

#endif // ESTRUCTURAS_H