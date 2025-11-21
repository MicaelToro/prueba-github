// funciones.c
#include <math.h>
#include <stdio.h>
#include "funciones.h"

void copiarCadena(char destino[MAX_NOMBRE], const char origen[MAX_NOMBRE]) {
    int i = 0;
    while(origen[i] != '\0' && i < MAX_NOMBRE - 1) {
        destino[i] = origen[i];
        i++;
    }
    destino[i] = '\0';
}

int compararCadenas(const char cadena1[MAX_NOMBRE], const char cadena2[MAX_NOMBRE]) {
    int i = 0;
    while(cadena1[i] != '\0' && cadena2[i] != '\0') {
        if(cadena1[i] != cadena2[i])
            return 0;
        i++;
    }
    return (cadena1[i] == cadena2[i]);
}

void ingresarCatalogo(char nombres[MAX_PRODUCTOS][MAX_NOMBRE], int cantidades[MAX_PRODUCTOS], int tiempos[MAX_PRODUCTOS], int recursos[MAX_PRODUCTOS], int *numProductos) {
    int i, j;
    int n;
    printf("¿Cuántos productos va a ingresar? (máx %d): ", MAX_PRODUCTOS);
    scanf("%d", &n);
    getchar();
    if(n > MAX_PRODUCTOS) n = MAX_PRODUCTOS;
    for(i=0; i < n; i++) {
        printf("Ingrese nombre del producto %d: ", i+1);
        fgets(nombres[i], MAX_NOMBRE, stdin);
        j = 0;
        while(nombres[i][j] != '\0') j++;
        if(j > 0 && nombres[i][j-1] == '\n') nombres[i][j-1] = '\0';
        printf("Ingrese cantidad demandada: ");
        scanf("%d", &cantidades[i]);
        printf("Ingrese tiempo de fabricación por unidad (minutos): ");
        scanf("%d", &tiempos[i]);
        printf("Ingrese recursos necesarios por unidad: ");
        scanf("%d", &recursos[i]);
        getchar();
    }
    *numProductos = n;
}

void mostrarCatalogo(const char nombres[MAX_PRODUCTOS][MAX_NOMBRE], const int cantidades[MAX_PRODUCTOS], const int tiempos[MAX_PRODUCTOS], const int recursos[MAX_PRODUCTOS], int numProductos) {
    int i;
    printf("\nCatálogo actual:\n");
    for(i=0; i < numProductos; i++) {
        printf("%d. %s | Demanda: %d | Tiempo unidad: %d min | Recursos unidad: %d\n", i+1, nombres[i], cantidades[i], tiempos[i], recursos[i]);
    }
}

int buscarProducto(const char nombres[MAX_PRODUCTOS][MAX_NOMBRE], int numProductos, const char nombreBusqueda[MAX_NOMBRE]) {
    int i;
    for(i=0; i < numProductos; i++) {
        if(compararCadenas(nombres[i], nombreBusqueda))
            return i;
    }
    return -1;
}

void editarProducto(char nombres[MAX_PRODUCTOS][MAX_NOMBRE], int cantidades[MAX_PRODUCTOS], int tiempos[MAX_PRODUCTOS], int recursos[MAX_PRODUCTOS], int numProductos) {
    char nombreBusqueda[MAX_NOMBRE];
    int i, pos;
    printf("Ingrese nombre del producto a editar: ");
    fgets(nombreBusqueda, MAX_NOMBRE, stdin);
    i = 0;
    while(nombreBusqueda[i] != '\0') i++;
    if(i > 0 && nombreBusqueda[i-1] == '\n') nombreBusqueda[i-1] = '\0';
    pos = buscarProducto(nombres, numProductos, nombreBusqueda);
    if(pos != -1) {
        printf("Nuevo nombre del producto: ");
        fgets(nombres[pos], MAX_NOMBRE, stdin);
        i = 0;
        while(nombres[pos][i] != '\0') i++;
        if(i > 0 && nombres[pos][i-1] == '\n') nombres[pos][i-1] = '\0';
        printf("Nueva cantidad demandada: ");
        scanf("%d", &cantidades[pos]);
        printf("Nuevo tiempo de fabricación por unidad: ");
        scanf("%d", &tiempos[pos]);
        printf("Nuevos recursos necesarios por unidad: ");
        scanf("%d", &recursos[pos]);
        getchar();
    } else {
        printf("Producto no encontrado.\n");
    }
}

void eliminarProducto(char nombres[MAX_PRODUCTOS][MAX_NOMBRE], int cantidades[MAX_PRODUCTOS], int tiempos[MAX_PRODUCTOS], int recursos[MAX_PRODUCTOS], int *numProductos) {
    char nombreBusqueda[MAX_NOMBRE];
    int i, pos;
    printf("Ingrese nombre del producto a eliminar: ");
    fgets(nombreBusqueda, MAX_NOMBRE, stdin);
    i = 0;
    while(nombreBusqueda[i] != '\0') i++;
    if(i > 0 && nombreBusqueda[i-1] == '\n') nombreBusqueda[i-1] = '\0';
    pos = buscarProducto(nombres, *numProductos, nombreBusqueda);
    if(pos != -1) {
        for(i=pos; i < *numProductos-1; i++) {
            copiarCadena(nombres[i], nombres[i+1]);
            cantidades[i] = cantidades[i+1];
            tiempos[i] = tiempos[i+1];
            recursos[i] = recursos[i+1];
        }
        *numProductos -= 1;
        printf("Producto eliminado\n");
    } else {
        printf("Producto no encontrado.\n");
    }
}

void calcularTotales(const int cantidades[MAX_PRODUCTOS], const int tiempos[MAX_PRODUCTOS], const int recursos[MAX_PRODUCTOS], int numProductos, int *tiempoTotal, int *recursosTotales) {
    int i;
    *tiempoTotal = 0;
    *recursosTotales = 0;
    for(i=0; i < numProductos; i++) {
        *tiempoTotal += cantidades[i] * tiempos[i];
        *recursosTotales += cantidades[i] * recursos[i];
    }
}

void validarDemanda(int tiempoTotal, int recursosTotales, int tiempoDisponible, int recursosDisponibles, int *cumple) {
    *cumple = 1;
    if(tiempoTotal > tiempoDisponible || recursosTotales > recursosDisponibles)
        *cumple = 0;
}

