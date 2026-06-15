#include <stdio.h>
#include <string.h>

typedef struct {
    char codigo[20];
    char nombre[50];
    char marca[50];
    char responsable[50];
    char estado[20];
    float precio;
} Equipo;

void registrar() {
    FILE *archivo;
    Equipo equipo;

    archivo = fopen("equipos.dat", "ab");

    if (archivo == NULL) {
        printf("Error al abrir el archivo.\n");
        return;
    }

    printf("\nIngrese el codigo: ");
    scanf("%s", equipo.codigo);
    getchar();

    printf("Ingrese el nombre: ");
    fgets(equipo.nombre, sizeof(equipo.nombre),stdin);
    equipo.nombre[strcspn(equipo.nombre, "\n")] = 0;

    printf("Ingrese la marca: ");
    fgets(equipo.marca, sizeof(equipo.marca),stdin);
    equipo.marca[strcspn(equipo.marca, "\n")] = 0;

    printf("Responsable: ");
    fgets(equipo.responsable, sizeof(equipo.responsable),stdin);
    equipo.responsable[strcspn(equipo.responsable, "\n")] = 0;

    printf("Estado: ");
    fgets(equipo.estado, sizeof(equipo.estado),stdin);
    equipo.estado[strcspn(equipo.estado, "\n")] = 0;

    printf("Precio: ");
    scanf("%f", &equipo.precio);
    getchar();

    fwrite(&equipo, sizeof(Equipo), 1, archivo);

    fclose(archivo);

    printf("\nEquipo registrado correctamente.\n");
}
void mostar(){
    FILE *archivo;
    Equipo equipo;

    archivo = fopen("equipos.dat","rb");

    if (archivo==NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    printf("\n --Lista de equipos--\n");

    while(fread(&equipo, sizeof(Equipo), 1, archivo)==1){
        printf("\nCodigo: %s\n",equipo.codigo);
        printf("\nNombre: %s\n",equipo.nombre);
        printf("\nMarca: %s\n",equipo.marca);
        printf("\nResponsable: %s\n",equipo.responsable);
        printf("\nEstado: %s\n",equipo.estado);
        printf("\nPrecio: %.2f\n",equipo.precio);
        printf("============\n");
    }
    fclose(archivo);
    
}

int main(){
    int opc;
    do{
    printf("\n-- Sistema de control de equipos --\n");
    printf("1. Registrar equipo \n");
    printf("2. Mostrar equipos registrados \n");
    printf("3. Buscar equipo por codigo \n");
    printf("4. Modificar equipo \n");
    printf("5. Elimiar equipo \n");
    printf("6. Salir \n");
    printf("Seleccione una opcion: ");
    scanf("%d", &opc);
    
    switch (opc){
    case 1:
        registrar();
        break;

    case 2:
        mostar();
        break;
    
    }

    } while (opc !=6);

    return 0;
}