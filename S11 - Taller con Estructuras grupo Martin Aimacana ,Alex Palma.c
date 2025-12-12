#include <stdio.h>
#include <string.h>

#define MAX 10

struct Libro {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[12]; 
};

int total = 0;

int buscarID(struct Libro libros[], int id);

int main() {
    struct Libro libros[MAX];
    int opcion;

    do {
        printf("\n--- MENU BIBLIOTECA ---\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro\n");
        printf("4. Cambiar estado\n");
        printf("5. Eliminar libro\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);
        getchar();

        if (opcion == 1) {
            if (total >= MAX) {
                printf("No se pueden agregar mas libros.\n");
            } else {
                int id;
                printf("ID del libro: ");
                scanf("%d", &id);
                getchar();

                if (buscarID(libros, id) != -1) {
                    printf("Ese ID ya existe.\n");
                } else {
                    libros[total].id = id;

                    printf("Titulo: ");
                    fgets(libros[total].titulo, 100, stdin);
                    strtok(libros[total].titulo, "\n");

                    printf("Autor: ");
                    fgets(libros[total].autor, 50, stdin);
                    strtok(libros[total].autor, "\n");

                    printf("Anio de publicacion: ");
                    scanf("%d", &libros[total].anio);

                    strcpy(libros[total].estado, "Disponible");

                    total++;
                    printf("Libro registrado correctamente.\n");
                }
            }
        }

        else if (opcion == 2) {
            if (total == 0) {
                printf("No hay libros registrados.\n");
            } else {
                printf("\nID | TITULO | AUTOR | ANIO | ESTADO\n");
                for (int i = 0; i < total; i++) {
                    printf("%d | %s | %s | %d | %s\n",
                           libros[i].id,
                           libros[i].titulo,
                           libros[i].autor,
                           libros[i].anio,
                           libros[i].estado);
                }
            }
        }

        else if (opcion == 3) {
            int id;
            printf("Ingrese el ID a buscar: ");
            scanf("%d", &id);

            int pos = buscarID(libros, id);
            if (pos == -1) {
                printf("Libro no encontrado.\n");
            } else {
                printf("Titulo: %s\n", libros[pos].titulo);
                printf("Autor: %s\n", libros[pos].autor);
                printf("Anio: %d\n", libros[pos].anio);
                printf("Estado: %s\n", libros[pos].estado);
            }
        }

        else if (opcion == 4) {
            int id;
            printf("Ingrese ID del libro: ");
            scanf("%d", &id);

            int pos = buscarID(libros, id);
            if (pos == -1) {
                printf("Libro no encontrado.\n");
            } else {
                if (strcmp(libros[pos].estado, "Disponible") == 0) {
                    strcpy(libros[pos].estado, "Prestado");
                } else {
                    strcpy(libros[pos].estado, "Disponible");
                }
                printf("Estado cambiado correctamente.\n");
            }
        }

        else if (opcion == 5) {
            int id;
            printf("ID del libro a eliminar: ");
            scanf("%d", &id);

            int pos = buscarID(libros, id);
            if (pos == -1) {
                printf("Libro no encontrado.\n");
            } else {
                for (int i = pos; i < total - 1; i++) {
                    libros[i] = libros[i + 1];
                }
                total--;
                printf("Libro eliminado.\n");
            }
        }

    } while (opcion != 0);

    return 0;
}

int buscarID(struct Libro libros[], int id) {
    for (int i = 0; i < total; i++) {
        if (libros[i].id == id) {
            return i;
        }
    }
    return -1;
}
