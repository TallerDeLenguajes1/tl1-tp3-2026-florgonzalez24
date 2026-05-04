#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 100

void mostrarPersonas(char **arreV, int numNombres);
void buscaNombrePorID(char **arreV, int id, int numNombres);
int buscarNombrePorPalabra(char **arreV, char *palabraClave, int numNombres);

int main()
{
    char buff[M];
    char *nombre;
    char **nombres;

    int numNombres;
    printf("Ingrese la cantidad de nombres que desea ingresar: ");
    scanf("%d", &numNombres);

    nombres = (char **)malloc(sizeof(char *) * numNombres);

    for (int i = 0; i < numNombres; i++)
    {
        printf("Ingrese %i nombre: ", i + 1); // ingresa un nombre
        scanf("%s", buff);                    // se guarda el nombre en buff
        int longitud = strlen(buff);          // guardo la cantidad de letras que tiene el nombre (por eso es int)

        nombre = (char *)malloc(sizeof(char) * (longitud + 1)); // guardo memoria segun la longitud del nombre ingresado, y +1 por la marca final (\0)

        strcpy(nombre, buff); // copio el nombre de buff a nombre
        nombres[i] = nombre;
    }

    printf("\n------MUESTRO NOMBRES------\n");
    mostrarPersonas(nombres, numNombres);

    // INTERACCION DEL USUARIO PARA BUSCAR
    int opcion;

    do
    {
        printf("\nComo desea buscar?\n");
        printf("1 -> Por ID\n");
        printf("2 -> Por palabra clave\n");
        printf("0 -> Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion)
        {
        case 1:
        {
            // BUSCAR NOMRE POR ID
            printf("\n------BUSCO NOMBRE POR ID------\n");
            int i;
            printf("Ingrese el ID del nombre que desea buscar: ");
            scanf("%d", &i);

            buscaNombrePorID(nombres, i, numNombres);
            break;
        }
        case 2:
        {
            // BUSCAR NOMBRE POR PALABRA
            printf("\n------BUSCO NOMBRE POR PALABRA------\n");
            char palabraClave[20];
            printf("Ingrese una palabra clave para buscar entre la lista de nombres: ");
            scanf("%s", palabraClave);

            int pos = buscarNombrePorPalabra(nombres, palabraClave, numNombres);
            if (pos != -1)
            {
                printf("%s\n", nombres[pos]);
            }
            else
            {
                printf("No se encontro ningun nombre con la palabra ingresada\n");
            }
            break;
        }
        case 0:
        {
            printf("Saliendo del programa...\n");
            break;
        }
        default:
        {
            printf("Opcion ingresada INCORRECTA, por favor intente de nuevo\n");
        }
        }
    } while (opcion != 0);

    // LIBERO MEMORIAS (SIEMPRE AL FINAL)
    for (int i = 0; i < numNombres; i++)
    {
        free(nombres[i]); // borra cada nombre
    }

    free(nombres); // borra el arreglo

    return 0;
}

void mostrarPersonas(char **arreV, int numNombres)
{
    for (int i = 0; i < numNombres; i++)
    {
        printf("Nombre %i: %s\n", i + 1, arreV[i]);
    }
}

void buscaNombrePorID(char **arreV, int id, int numNombres)
{
    if (id > 0 && id <= numNombres)
    {
        printf("El nombre en la posicion %d es: %s\n", id, arreV[id - 1]);
    }
    else
    {
        printf("No se encontro el valor buscado\n");
    }
}

int buscarNombrePorPalabra(char **arreV, char *palabraClave, int numNombres)
{
    for (int i = 0; i < numNombres; i++)
    {
        if (strstr(arreV[i], palabraClave) != NULL)
        {
            return i;
        }
    }
    return -1;
}