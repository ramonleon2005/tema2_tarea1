#ifndef PRODUCTOS_H
#define PRODUCTOS_H

typedef struct {
    char codigo[20];
    char nombre[100];
    int cantidad_disponible;
    float costo;
    float precio_venta;
} Producto;

typedef struct {
    Producto *lista;
    int total_productos;
} Inventario;

// Funciones para cargar, procesar ventas y actualizar archivos
Inventario cargar_inventario(const char* nombre_archivo);
void liberar_inventario(Inventario *inv);
void registrar_ventas(Inventario *inv, const char* archivo_ventas, const char* archivo_productos);

#endif