#ifndef USUARIOS_H
#define USUARIOS_H

typedef struct {
    char usuario[30];
    char clave[30];
    char nombre[50];
} Usuario;


int cargar_usuarios(Usuario **lista, int *n);


void liberar_usuarios(Usuario *lista);


int validar_login(Usuario *lista, int n,
                  const char *user, const char *clave);

void mostrar_usuarios(Usuario *lista, int n);

#endif
