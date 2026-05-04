#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define M 100

// Arreglo global de tipos: se almacena en el segmento de datos, no requiere malloc
char *TiposProductos[] = {"Galletas", "Snack", "Cigarrillos", "Caramelos", "Bebidas"};

typedef struct Producto
{
    int ProductoID;       // Identificador secuencial
    int Cantidad;         // Valor aleatorio entre 1 y 10
    char *TipoProducto;   // Puntero a un elemento del arreglo global
    float PrecioUnitario; // Valor aleatorio entre 10 y 100
} Producto;

typedef struct Cliente
{
    int ClienteID;               // Identificador secuencial
    char *NombreCliente;         // Memoria dinámica según longitud de entrada
    int CantidadProductosAPedir; // Valor aleatorio entre 1 y 5
    Producto *Productos;         // Arreglo dinámico de estructuras Producto
} Cliente;

float calcularCostoProducto(Producto prod);
void mostrarTodo(Cliente *arreClientes, int numClientes);

int main()
{
    srand(time(NULL));

    int numClientes;
    printf("Ingrese la cantidad de clientes: ");
    scanf("%d", &numClientes);

    // 1. ASIGNACIÓN: Reservamos memoria para el vector de clientes en el heap
    Cliente *arreClientes = (Cliente *)malloc(sizeof(Cliente) * numClientes);

    char buff[M]; // Buffer temporal para la captura de strings

    for (int i = 0; i < numClientes; i++)
    {
        arreClientes[i].ClienteID = i + 1;

        printf("\n--- Cliente %d ---\n", i + 1);
        printf("Ingrese nombre del cliente: ");
        scanf("%s", buff);

        // 2. ASIGNACIÓN: Memoria justa para el nombre (+1 para el caracter nulo \0)
        arreClientes[i].NombreCliente = (char *)malloc(sizeof(char) * (strlen(buff) + 1));
        strcpy(arreClientes[i].NombreCliente, buff);

        arreClientes[i].CantidadProductosAPedir = (rand() % 5) + 1;
        int cantProd = arreClientes[i].CantidadProductosAPedir;

        // 3. ASIGNACIÓN: Reservamos el arreglo de productos para este cliente específico
        arreClientes[i].Productos = (Producto *)malloc(sizeof(Producto) * cantProd);

        //  CARGA DE PRODUCTOS DEL CLIENTE
        for (int j = 0; j < cantProd; j++)
        {
            arreClientes[i].Productos[j].ProductoID = j + 1;
            arreClientes[i].Productos[j].Cantidad = (rand() % 10) + 1;
            arreClientes[i].Productos[j].PrecioUnitario = (rand() % 91) + 10;
            arreClientes[i].Productos[j].TipoProducto = TiposProductos[rand() % 5];
        }
    }

    mostrarTodo(arreClientes, numClientes);

    // Debemos liberar de adentro hacia afuera para no perder punteros
    for (int i = 0; i < numClientes; i++)
    {
        free(arreClientes[i].NombreCliente); // Liberamos el string del nombre
        free(arreClientes[i].Productos);     // Liberamos el arreglo de productos
    }
    free(arreClientes); // Finalmente libero el arreglo de clientes

    return 0;
}

float calcularCostoProducto(Producto prod)
{
    return prod.Cantidad * prod.PrecioUnitario;
}

void mostrarTodo(Cliente *arreClientes, int numClientes)
{
    for (int i = 0; i < numClientes; i++)
    {
        float totalAPagar = 0;
        printf("\nID CLIENTE: %d", arreClientes[i].ClienteID);
        printf("\nNOMBRE: %s", arreClientes[i].NombreCliente);
        printf("\nCANTIDAD DE PRODUCTOS: %d", arreClientes[i].CantidadProductosAPedir);
        printf("\n----------------");

        for (int j = 0; j < arreClientes[i].CantidadProductosAPedir; j++)
        {
            Producto p = arreClientes[i].Productos[j];
            float costo = calcularCostoProducto(p); // Llamada funcional
            totalAPagar += costo;

            printf("\n-->Producto ID: %d", p.ProductoID);
            printf("\n-->Tipo: %s", p.TipoProducto);
            printf("\n-->Cantidad: %d", p.Cantidad);
            printf("\n-->Precio Unitario: $%.2f", p.PrecioUnitario);
            printf("\n-->Costo Total: $%.2f", costo);
            printf("\n----------------");
        }
        printf("\nTOTAL A ABONAR POR CLIENTE: $%.2f", totalAPagar);
    }
}