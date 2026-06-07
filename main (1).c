#include <stdio.h>
#include <string.h>

#define MAX 10


struct Libro {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[15];
};

int main() {
    struct Libro biblioteca[MAX];
    int total = 0;
    int opcion, i, j, idBuscar, encontrado;
    char tituloBuscar[100];

    do {
        printf("\n--- MENU BIBLIOTECA ---\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libros (Tabla)\n");
        printf("3. Buscar libro\n");
        printf("4. Actualizar estado\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);
        getchar(); // Limpia el salto de linea

        switch(opcion) {
            case 1: // Registrar
                if (total >= MAX) {
                    printf("Biblioteca llena (maximo 10 libros).\n");
                } else {
                    printf("\nID unico: ");
                    scanf("%d", &idBuscar);
                    getchar();

                    // Validar ID unico
                    encontrado = 0;
                    for(i = 0; i < total; i++) {
                        if(biblioteca[i].id == idBuscar) {
                            encontrado = 1;
                        }
                    }

                    if(encontrado) {
                        printf("Error: El ID ya existe.\n");
                    } else {
                        biblioteca[total].id = idBuscar;
                        printf("Titulo: ");
                        fgets(biblioteca[total].titulo, 100, stdin);
                        biblioteca[total].titulo[strcspn(biblioteca[total].titulo, "\n")] = '\0';
                        
                        printf("Autor: ");
                        fgets(biblioteca[total].autor, 50, stdin);
                        biblioteca[total].autor[strcspn(biblioteca[total].autor, "\n")] = '\0';
                        
                        printf("Ano de publicacion: ");
                        scanf("%d", &biblioteca[total].anio);
                        strcpy(biblioteca[total].estado, "Disponible");
                        total++;
                        printf("Libro registrado exitosamente.\n");
                    }
                }
                break;

            case 2: // Mostrar en tabla
                if (total == 0) {
                    printf("No hay libros registrados.\n");
                } else {
                    printf("\n%-5s %-30s %-20s %-6s %-12s\n", "ID", "TITULO", "AUTOR", "ANIO", "ESTADO");
                    printf("--------------------------------------------------------------------------\n");
                    for(i = 0; i < total; i++) {
                        printf("%-5d %-30s %-20s %-6d %-12s\n", 
                               biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor, biblioteca[i].anio, biblioteca[i].estado);
                    }
                }
                break;

            case 3: // Buscar por ID o Titulo
                if (total == 0) {
                    printf("No hay libros.\n");
                    break;
                }
                printf("1. Buscar por ID\n2. Buscar por Titulo\nOpcion: ");
                scanf("%d", &encontrado);
                getchar();

                if (encontrado == 1) {
                    printf("ID a buscar: ");
                    scanf("%d", &idBuscar);
                    for(i = 0; i < total; i++) {
                        if(biblioteca[i].id == idBuscar) {
                            printf("Encontrado -> ID: %d, %s de %s (%d) - [%s]\n", 
                                   biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor, biblioteca[i].anio, biblioteca[i].estado);
                            break;
                        }
                    }
                } else {
                    printf("Titulo a buscar: ");
                    fgets(tituloBuscar, 100, stdin);
                    tituloBuscar[strcspn(tituloBuscar, "\n")] = '\0';
                    for(i = 0; i < total; i++) {
                        if(strstr(biblioteca[i].titulo, tituloBuscar) != NULL) {
                            printf("Encontrado -> ID: %d, %s de %s (%d) - [%s]\n", 
                                   biblioteca[i].id, biblioteca[i].titulo, biblioteca[i].autor, biblioteca[i].anio, biblioteca[i].estado);
                        }
                    }
                }
                break;

            case 4: // Actualizar Estado
                printf("Ingrese ID del libro: ");
                scanf("%d", &idBuscar);
                encontrado = 0;
                for(i = 0; i < total; i++) {
                    if(biblioteca[i].id == idBuscar) {
                        encontrado = 1;
                        if(strcmp(biblioteca[i].estado, "Disponible") == 0) {
                            strcpy(biblioteca[i].estado, "Prestado");
                        } else {
                            strcpy(biblioteca[i].estado, "Disponible");
                        }
                        printf("Estado actualizado a: %s\n", biblioteca[i].estado);
                        break;
                    }
                }
                if(!encontrado) printf("Libro no encontrado.\n");
                break;

            case 5: // Eliminar Libro
                printf("Ingrese ID a eliminar: ");
                scanf("%d", &idBuscar);
                encontrado = 0;
                for(i = 0; i < total; i++) {
                    if(biblioteca[i].id == idBuscar) {
                        encontrado = 1;
                        // Mover los libros para borrar el actual
                        for(j = i; j < total - 1; j++) {
                            biblioteca[j] = biblioteca[j + 1];
                        }
                        total--;
                        printf("Libro eliminado.\n");
                        break;
                    }
                }
                if(!encontrado) printf("Libro no encontrado.\n");
                break;
        }
    } while(opcion != 6);

    return 0;
}