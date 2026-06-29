#ifndef USUARIOS_H
#define USUARIOS_H

typedef struct {
    char usuario[50];
    char clave[50];
    char nombre[100];
} Vendedor;

// Retorna 1 si el login es exitoso, 0 si falla (máximo 3 intentos permitidos)
int iniciar_sesion(const char* nombre_archivo);

#endif