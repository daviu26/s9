#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIBROS 10


typedef struct {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[15];
} Libro;


Libro biblioteca[MAX_LIBROS];
int cantidadLibros = 0;

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

bool existeID(int id) {
    for (int i = 0; i < cantidadLibros; i++) {
        if (biblioteca[i].id == id) {
            return true;
        }
    }
    return false;
}

void registrarLibro() {
    if (cantidadLibros >= MAX_LIBROS) {
        printf("\n[Error] La biblioteca está llena. No se pueden registrar más de %d libros.\n", MAX_LIBROS);
        return;
    }

    Libro nuevoLibro;
    
    printf("\n--- REGISTRAR NUEVO LIBRO ---\n");
    
    while (true) {
        printf("Ingrese el ID del libro (entero único): ");
        if (scanf("%d", &nuevoLibro.id) != 1) {
            printf("[Error] Entrada inválida. Debe ingresar un número entero.\n");
            limpiarBuffer();
            continue;
        }
        limpiarBuffer();
        
        if (existeID(nuevoLibro.id)) {
            printf("[Error] El ID %d ya existe. Ingrese un ID diferente.\n", nuevoLibro.id);
        } else {
            break;
        }
    }

    printf("Ingrese el título del libro: ");
    fgets(nuevoLibro.titulo, sizeof(nuevoLibro.titulo), stdin);
    nuevoLibro.titulo[strcspn(nuevoLibro.titulo, "\n")] = 0;

    printf("Ingrese el autor del libro: ");
    fgets(nuevoLibro.autor, sizeof(nuevoLibro.autor), stdin);
    nuevoLibro.autor[strcspn(nuevoLibro.autor, "\n")] = 0; 

    printf("Ingrese el año de publicación: ");
    while (scanf("%d", &nuevoLibro.anio) != 1) {
        printf("[Error] Entrada inválida. Debe ingresar un año válido: ");
        limpiarBuffer();
    }
    limpiarBuffer();
    strcpy(nuevoLibro.estado, "Disponible");

    biblioteca[cantidadLibros] = nuevoLibro;
    cantidadLibros++;

    printf("\n[Éxito] Libro '%s' registrado correctamente.\n", nuevoLibro.titulo);
}
void mostrarLibros() {
    if (cantidadLibros == 0) {
        printf("\n[Info] La biblioteca está vacía. No hay libros para mostrar.\n");
        return;
    }

    printf("\n--- LISTA DE LIBROS ---\n");
    printf("%-5s | %-30s | %-20s | %-6s | %-12s\n", "ID", "TÍTULO", "AUTOR", "AÑO", "ESTADO");
    printf("--------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < cantidadLibros; i++) {
        printf("%-5d | %-30.30s | %-20.20s | %-6d | %-12s\n", 
               biblioteca[i].id, 
               biblioteca[i].titulo, 
               biblioteca[i].autor, 
               biblioteca[i].anio, 
               biblioteca[i].estado);
    }
}

void buscarLibro() {
    if (cantidadLibros == 0) {
        printf("\n[Info] La biblioteca está vacía.\n");
        return;
    }

    int opcion;
    printf("\n--- BUSCAR LIBRO ---\n");
    printf("1. Buscar por ID\n");
    printf("2. Buscar por Título\n");
    printf("Seleccione una opción: ");
    scanf("%d", &opcion);
    limpiarBuffer();

    bool encontrado = false;

    if (opcion == 1) {
        int idBuscar;
        printf("Ingrese el ID a buscar: ");
        scanf("%d", &idBuscar);
        limpiarBuffer();

        for (int i = 0; i < cantidadLibros; i++) {
            if (biblioteca[i].id == idBuscar) {
                printf("\n[Libro Encontrado]\nID: %d\nTítulo: %s\nAutor: %s\nAño: %d\nEstado: %s\n", 
                       biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor, biblioteca[i].anio, biblioteca[i].estado);
                encontrado = true;
                break;
            }
        }
    } else if (opcion == 2) {
        char tituloBuscar[100];
        printf("Ingrese el título a buscar: ");
        fgets(tituloBuscar, sizeof(tituloBuscar), stdin);
        tituloBuscar[strcspn(tituloBuscar, "\n")] = 0;

        for (int i = 0; i < cantidadLibros; i++) {
            if (strcmp(biblioteca[i].titulo, tituloBuscar) == 0) { 
                printf("\n[Libro Encontrado]\nID: %d\nTítulo: %s\nAutor: %s\nAño: %d\nEstado: %s\n", 
                       biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor, biblioteca[i].anio, biblioteca[i].estado);
                encontrado = true;
                break;
            }
        }
    } else {
        printf("[Error] Opción no válida.\n");
        return;
    }

    if (!encontrado) {
        printf("\n[Aviso] No se encontró ningún libro con esos datos.\n");
    }
}

void actualizarEstado() {
    if (cantidadLibros == 0) {
        printf("\n[Info] La biblioteca está vacía.\n");
        return;
    }

    int idActualizar;
    printf("\n--- ACTUALIZAR ESTADO ---\n");
    printf("Ingrese el ID del libro a actualizar: ");
    scanf("%d", &idActualizar);
    limpiarBuffer();

    for (int i = 0; i < cantidadLibros; i++) {
        if (biblioteca[i].id == idActualizar) {
            if (strcmp(biblioteca[i].estado, "Disponible") == 0) {
                strcpy(biblioteca[i].estado, "Prestado");
            } else {
                strcpy(biblioteca[i].estado, "Disponible");
            }
            printf("\n[Éxito] El estado del libro '%s' se actualizó a: %s\n", biblioteca[i].titulo, biblioteca[i].estado);
            return;
        }
    }
    printf("\n[Error] No se encontró ningún libro con el ID %d.\n", idActualizar);
}
void eliminarLibro() {
    if (cantidadLibros == 0) {
        printf("\n[Info] La biblioteca está vacía.\n");
        return;
    }

    int idEliminar;
    printf("\n--- ELIMINAR LIBRO ---\n");
    printf("Ingrese el ID del libro que desea eliminar: ");
    scanf("%d", &idEliminar);
    limpiarBuffer();

    for (int i = 0; i < cantidadLibros; i++) {
        if (biblioteca[i].id == idEliminar) {
            for (int j = i; j < cantidadLibros - 1; j++) {
                biblioteca[j] = biblioteca[j + 1];
            }
            cantidadLibros--;
            printf("\n[Éxito] El libro con ID %d ha sido eliminado correctamente.\n", idEliminar);
            return;
        }
    }
    printf("\n[Error] No se encontró ningún libro con el ID %d.\n", idEliminar);
}
int main() {
    int opcion;

    do {
        printf("\n=========================================\n");
        printf("       SISTEMA DE GESTIÓN DE BIBLIOTECA    \n");
        printf("=========================================\n");
        printf("Libros registrados: %d/%d\n\n", cantidadLibros, MAX_LIBROS);
        printf("1. Registrar un libro\n");
        printf("2. Mostrar todos los libros\n");
        printf("3. Buscar un libro\n");
        printf("4. Actualizar estado de un libro\n");
        printf("5. Eliminar un libro\n");
        printf("6. Salir\n");
        printf("-----------------------------------------\n");
        printf("Seleccione una opción: ");
        
        if (scanf("%d", &opcion) != 1) {
            printf("\n[Error] Por favor, ingrese un número.\n");
            limpiarBuffer();
            continue;
        }
        limpiarBuffer();

        switch (opcion) {
            case 1: registrarLibro(); break;
            case 2: mostrarLibros(); break;
            case 3: buscarLibro(); break;
            case 4: actualizarEstado(); break;
            case 5: eliminarLibro(); break;
            case 6: printf("\nSaliendo del sistema... ¡Hasta pronto!\n"); break;
            default: printf("\n[Error] Opción no válida. Intente de nuevo.\n");
        }
    } while (opcion != 6);

    return 0;
}