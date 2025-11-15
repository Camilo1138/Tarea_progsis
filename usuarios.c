#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"

int cargar_usuarios(Usuario **lista, int *n) {
    FILE *f = fopen("vendedores.txt", "r");
    if (!f) {
        perror("Error abriendo vendedores.txt");
        return 0;
    }

    Usuario *tmp = NULL;
    int count = 0;
    char linea[256];

    while (fgets(linea, sizeof(linea), f)) {
       
        linea[strcspn(linea, "\r\n")] = '\0';

        
        if (strlen(linea) == 0) continue;

        Usuario u;
        char *token = strtok(linea, ",");
        if (!token) continue;
        strncpy(u.usuario, token, sizeof(u.usuario));
        u.usuario[sizeof(u.usuario)-1] = '\0';

        token = strtok(NULL, ",");
        if (!token) continue;
        strncpy(u.clave, token, sizeof(u.clave));
        u.clave[sizeof(u.clave)-1] = '\0';

        token = strtok(NULL, ",");
        if (!token) continue;
        strncpy(u.nombre, token, sizeof(u.nombre));
        u.nombre[sizeof(u.nombre)-1] = '\0';

        Usuario *nuevo = realloc(tmp, (count + 1) * sizeof(Usuario));
        if (!nuevo) {
            perror("Error de memoria en cargar_usuarios");
            free(tmp);
            fclose(f);
            return 0;
        }
        tmp = nuevo;
        tmp[count] = u;
        count++;
    }

    fclose(f);

    *lista = tmp;
    *n = count;
    return 1;
}

void liberar_usuarios(Usuario *lista) {
    free(lista);
}

int validar_login(Usuario *lista, int n,
                  const char *user, const char *clave) {
    for (int i = 0; i < n; i++) {
        if (strcmp(user, lista[i].usuario) == 0 &&
            strcmp(clave, lista[i].clave) == 0) {
            return 1; // encontrado
        }
    }
    return 0;
}

void mostrar_usuarios(Usuario *lista, int n) {
    for (int i = 0; i < n; i++) {
        printf("Usuario: %s, Nombre: %s\n",
               lista[i].usuario, lista[i].nombre);
    }
}
