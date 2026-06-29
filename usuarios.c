#include <stdio.h>
#include <string.h>
#include "usuarios.h"

int iniciar_sesion(const char* nombre_archivo) {
    char usr_input[50], pwd_input[50];
    int intentos = 0;
    
    while (intentos < 3) {
        printf("--- INICIO DE SESION ---\n");
        printf("Usuario: ");
        scanf("%49s", usr_input);
        printf("Clave: ");
        scanf("%49s", pwd_input);
        
        FILE *file = fopen(nombre_archivo, "r");
        if (!file) {
            printf("Error: No se pudo abrir %s\n", nombre_archivo);
            return 0;
        }
        
        char linea[256];
        int encontrado = 0;
        
        while (fgets(linea, sizeof(linea), file)) {
            Vendedor v;
            // Formato: Usuario,clave,Nombre
            sscanf(linea, "%[^,],%[^,],%[^\n]", v.usuario, v.clave, v.nombre);
            
            if (strcmp(usr_input, v.usuario) == 0 && strcmp(pwd_input, v.clave) == 0) {
                encontrado = 1;
                printf("Bienvenido, %s!\n\n", v.nombre);
                break;
            }
        }
        fclose(file);
        
        if (encontrado) return 1;
        
        intentos++;
        printf("Credenciales incorrectas. Intento %d de 3.\n\n", intentos);
    }
    
    printf("Sistema cerrado tras 3 intentos fallidos.\n"); 
    return 0;
}