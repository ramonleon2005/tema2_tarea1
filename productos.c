#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "productos.h"

Inventario cargar_inventario(const char* nombre_archivo) {
    Inventario inv;
    inv.lista = NULL;
    inv.total_productos = 0;
    
    FILE *file = fopen(nombre_archivo, "r");
    if (!file) return inv;
    
    char linea[256];
    while (fgets(linea, sizeof(linea), file)) {
        inv.lista = realloc(inv.lista, (inv.total_productos + 1) * sizeof(Producto));
        // Formato: Codigo,Nombre,cantidad,costo,precio 
        sscanf(linea, "%[^,],%[^,],%d,%f,%f", 
               inv.lista[inv.total_productos].codigo, 
               inv.lista[inv.total_productos].nombre, 
               &inv.lista[inv.total_productos].cantidad_disponible, 
               &inv.lista[inv.total_productos].costo, 
               &inv.lista[inv.total_productos].precio_venta);
        inv.total_productos++;
    }
    fclose(file);
    return inv;
}

void liberar_inventario(Inventario *inv) {
    if (inv->lista) {
        free(inv->lista);
        inv->lista = NULL;
    }
    inv->total_productos = 0;
}

int obtener_siguiente_factura(const char* archivo_ventas) {
    FILE *file = fopen(archivo_ventas, "r");
    if (!file) return 1; // Si no existe, empezamos en 1
    
    int num_factura = 0;
    char linea[256];
    while (fgets(linea, sizeof(linea), file)) {
        sscanf(linea, "%d,", &num_factura); // El primer dato es la factura 
    }
    fclose(file);
    return num_factura + 1; // Se incrementa en una unidad 
}

void actualizar_inventario_txt(Inventario *inv, const char* archivo_productos) {
    FILE *file = fopen(archivo_productos, "w");
    if (!file) return;
    for (int i = 0; i < inv->total_productos; i++) {
        fprintf(file, "%s,%s,%d,%.2f,%.2f\n", 
                inv->lista[i].codigo, inv->lista[i].nombre, 
                inv->lista[i].cantidad_disponible, inv->lista[i].costo, inv->lista[i].precio_venta);
    }
    fclose(file);
}

void registrar_ventas(Inventario *inv, const char* archivo_ventas, const char* archivo_productos) {
    char codigo_input[20];
    int cantidad_input;
    int num_factura = obtener_siguiente_factura(archivo_ventas);
    
    // Obtener fecha actual
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    char fecha_actual[11];
    sprintf(fecha_actual, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);

    // Estructuras temporales para el carrito de compras actual
    Producto carrito[100];
    int cant_comprada[100];
    int items_carrito = 0;
    float total_general = 0.0;
    
    while(1) {
        printf("Ingrese codigo del producto (o 'FIN' para terminar): ");
        scanf("%19s", codigo_input);
        if (strcmp(codigo_input, "FIN") == 0) break;
        
        printf("Ingrese cantidad a vender: ");
        scanf("%d", &cantidad_input);
        
        int idx = -1;
        for (int i = 0; i < inv->total_productos; i++) {
            if (strcmp(inv->lista[i].codigo, codigo_input) == 0) {
                idx = i; break;
            }
        }
        
        if (idx == -1) {
            printf("Producto no encontrado.\n");
        } else if (inv->lista[idx].cantidad_disponible < cantidad_input) {
            printf("Error: No se puede vender mas del inventario disponible (%d unidades disponibles).\n", inv->lista[idx].cantidad_disponible); 
        } else {
            // Se restaura lógicamente temporalmente para la venta
            carrito[items_carrito] = inv->lista[idx];
            cant_comprada[items_carrito] = cantidad_input;
            items_carrito++;
            printf("Agregado al carrito.\n");
        }
    }
    
    if (items_carrito == 0) {
        printf("Venta cancelada.\n");
        return;
    }
    
    // Mostrar Encabezado
    printf("\n--- DETALLE DE FACTURA ---\n");
    printf("Fecha: %s | Factura No: %d\n", fecha_actual, num_factura);
    printf("--------------------------------------------------\n");
    for (int i = 0; i < items_carrito; i++) {
        float subtotal = cant_comprada[i] * carrito[i].precio_venta;
        total_general += subtotal;
        printf("%s - %s | Cant: %d | P.U: %.2f | Subtotal: %.2f\n", 
               carrito[i].codigo, carrito[i].nombre, cant_comprada[i], carrito[i].precio_venta, subtotal);
    }
    printf("--------------------------------------------------\n");
    printf("TOTAL A PAGAR: %.2f\n", total_general);
    
    // Confirmación final 
    char confirmacion;
    printf("\n¿Desea confirmar la venta? (s/n): ");
    scanf(" %c", &confirmacion);
    
    if (confirmacion == 's' || confirmacion == 'S') {
        FILE *f_ventas = fopen(archivo_ventas, "a");
        for (int i = 0; i < items_carrito; i++) {
            // Guardar en ventas.txt
            fprintf(f_ventas, "%d,%s,%s,%d,%.2f,%.2f,%s\n", 
                    num_factura, carrito[i].codigo, carrito[i].nombre, 
                    cant_comprada[i], carrito[i].costo, carrito[i].precio_venta, fecha_actual);
            
            // Reducir inventario real en memoria
            for (int j = 0; j < inv->total_productos; j++) {
                if (strcmp(inv->lista[j].codigo, carrito[i].codigo) == 0) {
                    inv->lista[j].cantidad_disponible -= cant_comprada[i];
                    break;
                }
            }
        }
        fclose(f_ventas);
        
        // Actualizar archivo producto.txt con el nuevo stock
        actualizar_inventario_txt(inv, archivo_productos);
        printf("Venta registrada exitosamente. Inventario actualizado.\n");
    } else {
        printf("Venta descartada.\n");
    }
}