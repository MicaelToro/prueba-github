// main.c

#include <stdio.h>
#include "funciones.h"

int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    int cantidades[MAX_PRODUCTOS];
    int tiempos[MAX_PRODUCTOS];
    int recursos[MAX_PRODUCTOS];
    int numProductos = 0;
    int opcion;
    int tiempoTotal = 0, recursosTotales = 0, cumple = 0;
    int tiempoDisponible = 0, recursosDisponibles = 0;

    printf("Bienvenido al programa de optimización de producción\n");

    do {
        printf("\nMenu:\n");
        printf("1. Ingresar catálogo de productos\n");
        printf("2. Mostrar catálogo\n");
        printf("3. Editar producto\n");
        printf("4. Eliminar producto\n");
        printf("5. Calcular totales (tiempo y recursos)\n");
        printf("6. Validar si es posible cumplir la demanda\n");
        printf("0. Salir\n");
        printf("Ingrese una opción: ");
        scanf("%d", &opcion);
        getchar();

        switch(opcion) {
            case 1:
                ingresarCatalogo(nombres, cantidades, tiempos, recursos, &numProductos);
                break;
            case 2:
                mostrarCatalogo(nombres, cantidades, tiempos, recursos, numProductos);
                break;
            case 3:
                editarProducto(nombres, cantidades, tiempos, recursos, numProductos);
                break;
            case 4:
                eliminarProducto(nombres, cantidades, tiempos, recursos, &numProductos);
                break;
            case 5:
                calcularTotales(cantidades, tiempos, recursos, numProductos, &tiempoTotal, &recursosTotales);
                printf("Tiempo total requerido: %d minutos\n", tiempoTotal);
                printf("Recursos totales requeridos: %d\n", recursosTotales);
                break;
            case 6:
                printf("Ingrese el tiempo disponible: ");
                scanf("%d", &tiempoDisponible);
                printf("Ingrese los recursos disponibles: ");
                scanf("%d", &recursosDisponibles);
                getchar();
                calcularTotales(cantidades, tiempos, recursos, numProductos, &tiempoTotal, &recursosTotales);
                validarDemanda(tiempoTotal, recursosTotales, tiempoDisponible, recursosDisponibles, &cumple);
                if(cumple)
                    printf("Sí se puede cumplir la demanda\n");
                else
                    printf("No se puede cumplir la demanda con los recursos y tiempo disponibles.\n");
                break;
            case 0:
                printf("Fin\n");
                break;
            default:
                printf("Opción inválida.\n");
        }
    } while(opcion != 0);

    return 0;
}
