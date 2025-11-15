#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "productos.h"

int cargar_productos(Producto **lista, int *n) {
    FILE *f = fopen("producto.txt", "r");
    if (!f) {
        perror("Error abriendo producto.txt");
        return 0;
    }

    Producto *tmp = NULL;
    int count = 0;
    char linea[256];

    while (fgets(linea, sizeof(linea), f)) {
        linea[strcspn(linea, "\r\n")] = '\0';
        if (strlen(linea) == 0) continue;

        Producto p;
        char *token = strtok(linea, ",");
        if (!token) continue;
        strncpy(p.codigo, token, sizeof(p.codigo));
        p.codigo[sizeof(p.codigo)-1] = '\0';

        token = strtok(NULL, ",");
        if (!token) continue;
        strncpy(p.nombre, token, sizeof(p.nombre));
        p.nombre[sizeof(p.nombre)-1] = '\0';

        token = strtok(NULL, ",");
        if (!token) continue;
        p.cantidad = atoi(token);

        token = strtok(NULL, ",");
        if (!token) continue;
        p.costo = (float)atof(token);

        token = strtok(NULL, ",");
        if (!token) continue;
        p.precio_venta = (float)atof(token);

        Producto *nuevo = realloc(tmp, (count + 1) * sizeof(Producto));
        if (!nuevo) {
            perror("Error de memoria en cargar_productos");
            free(tmp);
            fclose(f);
            return 0;
        }
        tmp = nuevo;
        tmp[count] = p;
        count++;
    }

    fclose(f);

    *lista = tmp;
    *n = count;
    return 1;
}

int guardar_productos(Producto *lista, int n) {
    FILE *f = fopen("producto.txt", "w");
    if (!f) {
        perror("Error abriendo producto.txt para escribir");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        fprintf(f, "%s,%s,%d,%.2f,%.2f\n",
                lista[i].codigo,
                lista[i].nombre,
                lista[i].cantidad,
                lista[i].costo,
                lista[i].precio_venta);
    }

    fclose(f);
    return 1;
}

int buscar_producto_por_codigo(Producto *lista, int n,
                               const char *codigo) {
    for (int i = 0; i < n; i++) {
        if (strcmp(lista[i].codigo, codigo) == 0)
            return i;
    }
    return -1;
}

int descontar_inventario(Producto *lista, int n,
                         const char *codigo, int cantidad) {
    int idx = buscar_producto_por_codigo(lista, n, codigo);
    if (idx == -1) return 0;

    if (lista[idx].cantidad < cantidad)
        return 0;

    lista[idx].cantidad -= cantidad;
    return 1;
}

void liberar_productos(Producto *lista) {
    free(lista);
}

void mostrar_producto(const Producto *p) {
    printf("Codigo: %s, Nombre: %s, Cant: %d, Costo: %.2f, PVP: %.2f\n",
           p->codigo, p->nombre, p->cantidad,
           p->costo, p->precio_venta);
}

void mostrar_productos(Producto *lista, int n) {
    for (int i = 0; i < n; i++) {
        mostrar_producto(&lista[i]);
    }
}
