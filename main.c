#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"
#include "productos.h"

typedef struct {
    Producto *producto;  
    int cantidad;        
} ItemVenta;


int proceso_login(Usuario **listaUsuarios, int *nUsuarios);
int obtener_ultimo_numero_factura(const char *archivoVentas);
void ingresar_items_venta(Producto *productos, int nProductos,
                          ItemVenta **items, int *nItems);
void mostrar_resumen_factura(int numFactura, const char *fecha,
                             ItemVenta *items, int nItems);
int aplicar_venta_a_inventario(ItemVenta *items, int nItems,
                               Producto *productos, int nProductos);
int registrar_venta_en_archivo(const char *archivoVentas,
                               int numFactura, const char *fecha,
                               ItemVenta *items, int nItems);
void liberar_items_venta(ItemVenta *items);

/* MAIN */
int main(void) {
    Usuario *usuarios = NULL;
    int nUsuarios = 0;

    if (!proceso_login(&usuarios, &nUsuarios)) {
        printf("Acceso denegado. Saliendo...\n");
        return 0;
    }

    Producto *productos = NULL;
    int nProductos = 0;

    if (!cargar_productos(&productos, &nProductos)) {
        printf("No se pudieron cargar los productos.\n");
        liberar_usuarios(usuarios);
        return 0;
    }

    int ultimo = obtener_ultimo_numero_factura("ventas.txt");
    int numFactura = ultimo + 1;

    char fecha[11]; // "AAAA-MM-DD" + '\0'
    printf("Ingrese fecha de venta (AAAA-MM-DD): ");
    scanf("%10s", fecha);

    ItemVenta *items = NULL;
    int nItems = 0;

    ingresar_items_venta(productos, nProductos, &items, &nItems);

    if (nItems == 0) {
        printf("No se ingreso ningun item de venta.\n");
        liberar_usuarios(usuarios);
        liberar_productos(productos);
        return 0;
    }

    mostrar_resumen_factura(numFactura, fecha, items, nItems);

    char confirmar;
    printf("Confirmar venta? (s/n): ");
    scanf(" %c", &confirmar);

    if (confirmar == 's' || confirmar == 'S') {
        if (!aplicar_venta_a_inventario(items, nItems, productos, nProductos)) {
            printf("Error al aplicar venta al inventario.\n");
        } else {
            if (!guardar_productos(productos, nProductos)) {
                printf("Error al guardar productos actualizados.\n");
            }
            if (!registrar_venta_en_archivo("ventas.txt",
                                            numFactura, fecha,
                                            items, nItems)) {
                printf("Error al registrar la venta en el archivo.\n");
            } else {
                printf("Venta registrada correctamente.\n");
            }
        }
    } else {
        printf("Venta cancelada. No se realizaron cambios.\n");
    }

    liberar_items_venta(items);
    liberar_usuarios(usuarios);
    liberar_productos(productos);

    return 0;
}



int proceso_login(Usuario **listaUsuarios, int *nUsuarios) {
    if (!cargar_usuarios(listaUsuarios, nUsuarios)) {
        printf("No se pudo cargar el archivo de vendedores.\n");
        return 0;
    }

    int intentos = 0;
    char user[30], pass[30];

    while (intentos < 3) {
        printf("=== LOGIN ===\n");
        printf("Usuario: ");
        scanf("%29s", user);
        printf("Clave: ");
        scanf("%29s", pass);

        if (validar_login(*listaUsuarios, *nUsuarios, user, pass)) {
            printf("Login correcto. Bienvenido.\n");
            return 1;
        } else {
            printf("Datos incorrectos. Intento %d de 3.\n", intentos + 1);
        }
        intentos++;
    }

    return 0; 
}

int obtener_ultimo_numero_factura(const char *archivoVentas) {
    FILE *f = fopen(archivoVentas, "r");
    if (!f) {
        
        return 0;
    }

    char linea[256];
    int ultimo = 0;

    while (fgets(linea, sizeof(linea), f)) {
        linea[strcspn(linea, "\r\n")] = '\0';
        if (strlen(linea) == 0) continue;

        char *token = strtok(linea, ",");
        if (!token) continue;

        int num = atoi(token);
        if (num > ultimo) {
            ultimo = num;
        }
    }

    fclose(f);
    return ultimo;
}

void ingresar_items_venta(Producto *productos, int nProductos,
                          ItemVenta **items, int *nItems) {
    ItemVenta *tmp = NULL;
    int count = 0;
    char opcion = 's';

    while (opcion == 's' || opcion == 'S') {
        char codigo[20];
        int cantidad;

        printf("Ingrese codigo de producto: ");
        scanf("%19s", codigo);

        int idx = buscar_producto_por_codigo(productos, nProductos, codigo);
        if (idx == -1) {
            printf("Producto no encontrado.\n");
        } else {
            printf("Producto encontrado: %s (stock: %d, PVP: %.2f)\n",
                   productos[idx].nombre,
                   productos[idx].cantidad,
                   productos[idx].precio_venta);

            printf("Cantidad a vender: ");
            scanf("%d", &cantidad);

            if (cantidad <= 0) {
                printf("Cantidad invalida.\n");
            } else if (cantidad > productos[idx].cantidad) {
                printf("No hay suficiente inventario.\n");
            } else {
                ItemVenta *nuevo =
                    realloc(tmp, (count + 1) * sizeof(ItemVenta));
                if (!nuevo) {
                    perror("Error de memoria en ingresar_items_venta");
                    free(tmp);
                    *items = NULL;
                    *nItems = 0;
                    return;
                }
                tmp = nuevo;
                tmp[count].producto = &productos[idx];
                tmp[count].cantidad = cantidad;
                count++;
                printf("Item agregado a la venta.\n");
            }
        }

        printf("Desea agregar otro producto? (s/n): ");
        scanf(" %c", &opcion);
    }

    *items = tmp;
    *nItems = count;
}

void mostrar_resumen_factura(int numFactura, const char *fecha,
                             ItemVenta *items, int nItems) {
    printf("\n===== RESUMEN DE FACTURA =====\n");
    printf("Factura Nro: %d\n", numFactura);
    printf("Fecha: %s\n\n", fecha);

    float totalGeneral = 0.0f;

    printf("%-10s %-20s %8s %10s %10s\n",
           "Codigo", "Producto", "Cant", "P.Unit", "Total");
    printf("-------------------------------------------------------------\n");

    for (int i = 0; i < nItems; i++) {
        Producto *p = items[i].producto;
        int cant = items[i].cantidad;
        float total = cant * p->precio_venta;
        totalGeneral += total;

        printf("%-10s %-20s %8d %10.2f %10.2f\n",
               p->codigo, p->nombre, cant, p->precio_venta, total);
    }

    printf("-------------------------------------------------------------\n");
    printf("TOTAL GENERAL: %.2f\n\n", totalGeneral);
}

int aplicar_venta_a_inventario(ItemVenta *items, int nItems,
                               Producto *productos, int nProductos) {
    (void) nProductos; 

    for (int i = 0; i < nItems; i++) {
        Producto *p = items[i].producto;
        if (p->cantidad < items[i].cantidad) {
            printf("Error: inventario insuficiente para %s.\n", p->codigo);
            return 0;
        }
    }

    
    for (int i = 0; i < nItems; i++) {
        Producto *p = items[i].producto;
        p->cantidad -= items[i].cantidad;
    }
    return 1;
}

int registrar_venta_en_archivo(const char *archivoVentas,
                               int numFactura, const char *fecha,
                               ItemVenta *items, int nItems) {
    FILE *f = fopen(archivoVentas, "a");
    if (!f) {
        perror("Error abriendo ventas.txt para escribir");
        return 0;
    }

    for (int i = 0; i < nItems; i++) {
        Producto *p = items[i].producto;
        int cant = items[i].cantidad;
        fprintf(f, "%d,%s,%s,%d,%.2f,%.2f,%s\n",
                numFactura,
                p->codigo,
                p->nombre,
                cant,
                p->costo,
                p->precio_venta,
                fecha);
    }

    fclose(f);
    return 1;
}

void liberar_items_venta(ItemVenta *items) {
    free(items);
}
