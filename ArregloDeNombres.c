#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 5
#define M 100

void mostrarPersonas(char **arreV);
void buscaNombrePorID(char **arreV, int id);
int buscarNombrePorPalabra(char **arreV, char *palabraClave);

int main()
{
    char buff[M];
    char *nombre;
    char **nombres;

    nombres = (char **)malloc(sizeof(char *) * N);

    for (int i = 0; i < N; i++)
    {
        printf("Ingrese %i nombre: ", i + 1); // ingresa un nombre
        scanf("%s", buff);                    // se guarda el nombre en buff
        int longitud = strlen(buff);          // guardo la cantidad de letras que tiene el nombre (por eso es int)

        nombre = (char *)malloc(sizeof(char) * (longitud + 1)); // guardo memoria segun la longitud del nombre ingresado, y +1 por la marca final (\0)

        strcpy(nombre, buff); // copio el nombre de buff a nombre
        nombres[i] = nombre;
    }

    mostrarPersonas(nombres);

    //BUSCAR NOMRE POR ID
    int i;
    printf("Ingrese el ID del nombre que desea buscar: ");
    scanf("%d", &i);

    buscaNombrePorID(nombres, i);

    //BUSCAR NOMBRE POR PALABRA
    char palabraClave[20];
    printf("Ingrese una palbra clave para buscar entre la lista de nombres: ");
    scanf("%s", palabraClave);

    int pos = buscarNombrePorPalabra(nombres, palabraClave);
    if (pos != -1)
    {
        printf("%s\n", nombres[pos]);
    }
    else
    {
        printf("No se encontro ningun nombre con la palabra ingresada");
    }

    for (int i = 0; i < N; i++)
    {
        free(nombres[i]); // borra cada nombre
    }

    free(nombres); // borra el arreglo

    return 0;
}

void mostrarPersonas(char **arreV)
{
    for (int i = 0; i < N; i++)
    {
        printf("Nombre %i: %s \n", i + 1, arreV[i]);
    }
}

void buscaNombrePorID(char **arreV, int id){
    if (id >= 0 && id <= N)
    {
        printf("El nombre en la posicion %d es: %s ", id, arreV[id-1]);
    } else
    {
        printf("No se encontro el valor buscado");
    }
}

int buscarNombrePorPalabra(char **arreV, char *palabraClave)
{
    for (int i = 0; i < N; i++)
    {
        if (strstr(arreV[i], palabraClave) != NULL)
        {
            return i;
        }
        else
        {
            return -1;
        }
    }
}
