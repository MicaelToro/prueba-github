// funciones.h

#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 30

void ingresarCatalogo(char nombres[MAX_PRODUCTOS][MAX_NOMBRE], int cantidades[MAX_PRODUCTOS], int tiempos[MAX_PRODUCTOS], int recursos[MAX_PRODUCTOS], int *numProductos);
void mostrarCatalogo(const char nombres[MAX_PRODUCTOS][MAX_NOMBRE], const int cantidades[MAX_PRODUCTOS], const int tiempos[MAX_PRODUCTOS], const int recursos[MAX_PRODUCTOS], int numProductos);
int buscarProducto(const char nombres[MAX_PRODUCTOS][MAX_NOMBRE], int numProductos, const char nombreBusqueda[MAX_NOMBRE]);
void editarProducto(char nombres[MAX_PRODUCTOS][MAX_NOMBRE], int cantidades[MAX_PRODUCTOS], int tiempos[MAX_PRODUCTOS], int recursos[MAX_PRODUCTOS], int numProductos);
void eliminarProducto(char nombres[MAX_PRODUCTOS][MAX_NOMBRE], int cantidades[MAX_PRODUCTOS], int tiempos[MAX_PRODUCTOS], int recursos[MAX_PRODUCTOS], int *numProductos);

void calcularTotales(const int cantidades[MAX_PRODUCTOS], const int tiempos[MAX_PRODUCTOS], const int recursos[MAX_PRODUCTOS], int numProductos, int *tiempoTotal, int *recursosTotales);
void validarDemanda(int tiempoTotal, int recursosTotales, int tiempoDisponible, int recursosDisponibles, int *cumple);

void copiarCadena(char destino[MAX_NOMBRE], const char origen[MAX_NOMBRE]);
int compararCadenas(const char cadena1[MAX_NOMBRE], const char cadena2[MAX_NOMBRE]);

