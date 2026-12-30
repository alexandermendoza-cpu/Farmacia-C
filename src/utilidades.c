#include "utilidades.h"

// Valida que una fecha tenga el formato correcto DD/MM/AAAA
int validarFecha(const char *fecha) {
    if (fecha == NULL) return 0;
    if (strlen(fecha) != 10) return 0;
    if (fecha[2] != '/' || fecha[5] != '/') return 0;

    // Se extraen dia, mes y anio de la cadena
    int dia = (fecha[0] - '0') * 10 + (fecha[1] - '0');
    int mes = (fecha[3] - '0') * 10 + (fecha[4] - '0');
    int anio = (fecha[6] - '0') * 1000 + (fecha[7] - '0') * 100 +
               (fecha[8] - '0') * 10 + (fecha[9] - '0');

    // Se verifican rangos basicos para considerar la fecha valida
    if (anio < 1900 || anio > 2100) return 0;
    if (mes < 1 || mes > 12) return 0;
    if (dia < 1 || dia > 31) return 0;

    return 1;
}

// Obtiene la fecha actual del sistema y la almacena como texto
void obtenerFechaActual(char *buffer) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    sprintf(buffer, "%02d/%02d/%04d", tm->tm_mday, tm->tm_mon + 1, tm->tm_year + 1900);
}

// Convierte una fecha a un numero de dias para comparar fechas
int fechaADias(const char *fecha) {
    int dia = (fecha[0] - '0') * 10 + (fecha[1] - '0');
    int mes = (fecha[3] - '0') * 10 + (fecha[4] - '0');
    int anio = (fecha[6] - '0') * 1000 + (fecha[7] - '0') * 100 +
               (fecha[8] - '0') * 10 + (fecha[9] - '0');

    // Se aplica la formula de dias julianos para la conversion
    int a = (14 - mes) / 12;
    int y = anio + 4800 - a;
    int m = mes + 12 * a - 3;

    return dia + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045;
}

// Compara dos fechas. Devuelve negativo si f1 es menor, 0 si son iguales y positivo si f1 es mayor
int compararFechas(const char *f1, const char *f2) {
    int d1 = fechaADias(f1);
    int d2 = fechaADias(f2);
    return d1 - d2;
}

// Calcula los dias restantes hasta la caducidad (negativo si ya caduco)
int diasHastaCaducidad(const char *fechaCaducidad) {
    char hoy[11];
    obtenerFechaActual(hoy);
    return fechaADias(fechaCaducidad) - fechaADias(hoy);
}

// Limpia el buffer de entrada para descartar caracteres sobrantes
void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Lee una linea de texto mostrando un mensaje previo
void leerCadena(const char *mensaje, char *buffer, int tam) {
    printf("%s", mensaje);
    if (fgets(buffer, tam, stdin)) {
        // Se elimina el salto de linea que agrega fgets
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

// Solicita un numero entero y valida la entrada
int leerEntero(const char *mensaje) {
    int valor;
    printf("%s", mensaje);
    while (scanf("%d", &valor) != 1) {
        printf("Entrada invalida. Intente de nuevo: ");
        limpiarBuffer();
    }
    limpiarBuffer();
    return valor;
}

// Solicita un numero decimal (float) y valida la entrada
float leerFloat(const char *mensaje) {
    float valor;
    printf("%s", mensaje);
    while (scanf("%f", &valor) != 1) {
        printf("Entrada invalida. Intente de nuevo: ");
        limpiarBuffer();
    }
    limpiarBuffer();
    return valor;
}

// Realiza una pausa para que el usuario lea el mensaje antes de continuar
void pausar(void) {
    printf("\nPresione Enter para continuar...");
    limpiarBuffer();
}

// Limpia la pantalla
void limpiarPantalla(void) {
#ifdef _WIN32
    system("cls"); // windows
#else
    system("clear"); // linux/mac
#endif
}