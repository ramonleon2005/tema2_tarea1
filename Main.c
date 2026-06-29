#include <stdio.h>
#include <stdlib.h>
#include "usuarios.h"
#include "productos.h"

int main() {
    // Archivos deben estar en la misma ruta
    const char *arch_vendedores = "vendedores.txt";
    const char *arch_productos = "producto.txt";
    const char *arch_ventas = "ventas.txt";
    
    // 1. Iniciar sesión
    if (!iniciar_sesion(arch_vendedores)) {
        return EXIT_FAILURE;
    }
    
    // 2. Cargar inventario en memoria dinámica
    Inventario mi_inventario = cargar_inventario(arch_productos);
    if (mi_inventario.total_productos == 0) {
        printf("No se pudo cargar el inventario o está vacío.\n");
        return EXIT_FAILURE;
    }
    
    // 3. Flujo de ventas
    char opcion;
    do {
        registrar_ventas(&mi_inventario, arch_ventas, arch_productos);
        printf("\n¿Desea registrar otra factura nueva? (s/n): ");
        scanf(" %c", &opcion);
    } while (opcion == 's' || opcion == 'S');
    
    // 4. Liberar memoria
    liberar_inventario(&mi_inventario);
    printf("Sistema finalizado.\n");
    
    return EXIT_SUCCESS;
}