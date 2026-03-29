#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
typedef struct 
{
    char titulo[50];
    char autor [50];
    char isbn[20];
    int anio;
    int ejemplares;

}Inventario;


void gestionarInventario(Inventario *libros, int numLibros);
int cargarLibros(Inventario *libros);
void agregarLibros(Inventario *libros, int *numLibros);
void listarLibros(Inventario *libros, int numLibros);
void buscarLibro(Inventario *libros, int numLibros);
void menuRegistralibro();
void normalizarLetras(char *cadena);

int main()
{
    Inventario libros[100];
    int numLibros = 0;
    int opcion;

    numLibros = cargarLibros(libros);

    do
    {
        menuRegistralibro();
        scanf("%d", &opcion);
        switch (opcion)
        {
        case 1:
            agregarLibros(libros, &numLibros);
            break;
        case 2:
            listarLibros(libros, numLibros);
            break;
        case 3:
            gestionarInventario(libros, numLibros);
            printf("Inventario guardado.\n");
            break;
        case 4:
            buscarLibro(libros, numLibros);
             break;
        case 5:
            printf("Graciapor uskjsf.\n");
            break;
        default:
            printf("Opcion no valida\n");
        }
    } while (opcion != 5);

    return 0;
}

void gestionarInventario(Inventario *libros, int numLibros)
{
    FILE *archivo = fopen("Inventario.txt", "w");
    if (archivo == NULL)
    {
        printf("No se puede abrir el archivo\n");
        return;
    }

    for (int i = 0; i < numLibros; i++){
        fprintf(archivo, "%s | %s | %s | %d | %d\n",libros[i].titulo, libros[i].autor, libros[i].isbn, libros[i].anio, libros[i].ejemplares);
    }

    fclose(archivo);
}
int cargarLibros(Inventario *libros)
{
    FILE *archivo = fopen("Inventario.txt", "r");
    if (archivo == NULL)
    {
        printf("No se puede abrir el archivo (se creara uno nuevo)\n");
        return 0;
    }

    int i = 0;
   while (fscanf(archivo, " %49[^|]|%49[^|]|%6[^|]|%d|%d\n",libros[i].titulo, libros[i].autor, libros[i].isbn, &libros[i].anio, &libros[i].ejemplares) != EOF)
    {
    i++;
}
    fclose(archivo);
    return i;
}


void agregarLibros(Inventario *libros, int *numLibros)
{
    Inventario nuevoLibro;
    printf("Ingrese el titulo del libro: ");
    scanf("%s", nuevoLibro.titulo);
    printf("Ingrese el autor del libro: ");
    scanf("%s", nuevoLibro.autor);
    printf("Ingrese el ISBN (6 digitos): ");
    scanf("%6s", nuevoLibro.isbn);
    printf("Ingrese el anio del libro: ");
    scanf("%d", &nuevoLibro.anio);
    printf("Ingrese el numero de ejemplares: ");
    scanf("%d", &nuevoLibro.ejemplares);


    libros[*numLibros] = nuevoLibro;
    (*numLibros)++;

    printf("Libro agregado con exito.\n");
}
void listarLibros(Inventario *libros, int numLibros){
    if (numLibros == 0)
    {
        printf("No hay libros en el inventario\n");
        return;

    }
    printf("\nTitulo\tAutor\tISBN\tAnio\tEjemplares\n");
    for (int i = 0; i < numLibros; i++)
    {
        printf("%s\t%s\t%s\t%d\t%d\n",libros[i].titulo, libros[i].autor, libros[i].isbn, libros[i].anio, libros[i].ejemplares);
    }
}

void buscarLibro(Inventario *libros, int numLibros)
{
    int opcion;
    char textoBuscado[50];
    int encontrado = 0;

    printf("\nBuscar libro por:\n");
    printf("1. Titulo\n");
    printf("2. Autor\n");
    printf("Seleccione una opcion: ");
    scanf("%d", &opcion);

    printf("Ingrese el texto a buscar: ");
    scanf(" %[^\n]", textoBuscado); 

    for (int i = 0; i < numLibros; i++)
    {
        if ((opcion == 1 && strstr(libros[i].titulo, textoBuscado) != NULL) || (opcion == 2 && strstr(libros[i].autor, textoBuscado) != NULL))
        {
            printf("\nLibro encontrado:\n");
            printf("Titulo: %s\n", libros[i].titulo);
            printf("Autor: %s\n", libros[i].autor);
            printf("ISBN: %s\n", libros[i].isbn);
            printf("Anio: %d\n", libros[i].anio);
            printf("Ejemplares: %d\n", libros[i].ejemplares);

            encontrado = 1;
        }
    }

    if (!encontrado)
    {
        printf("No se encontraron resultados.\n");
    }
}


void menuRegistralibro()
{
    printf("\n\tGestion de inventario\n");
    printf("1. Agregar libro\n");
    printf("2. Mostrar libros\n");
    printf("3. Guardar inventario\n");
    printf("4. Buscar libro\n");
    printf("5. Salir\n");
    printf("Seleccione una opcion: ");



}



void normalizarLetras(char *cadena)
{
    for (int i = 0; cadena[i]; i++)
    {
        cadena[i] = tolower(cadena[i]);
    }
}