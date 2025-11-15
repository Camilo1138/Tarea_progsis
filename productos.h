#ifndef PRODUCTOS_H
#define PRODUCTOS_H

typedef struct {
    char codigo[20];
    char nombre[50];
    int  cantidad;
    float costo;
    float precio_venta;
} Producto;


int cargar_productos(Producto **lista, int *n);


int guardar_productos(Producto *lista, int n);


int buscar_producto_por_codigo(Producto *lista, int n,
                               const char *codigo);


int descontar_inventario(Producto *lista, int n,
                         const char *codigo, int cantidad);


void liberar_productos(Producto *lista);


void mostrar_producto(const Producto *p);
void mostrar_productos(Producto *lista, int n);

#endif
