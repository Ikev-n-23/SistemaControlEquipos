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

    printf("Ingrese el responsable: ");
    fgets(equipo.responsable, sizeof(equipo.responsable),stdin);
    equipo.responsable[strcspn(equipo.responsable, "\n")] = 0;

    printf("Ingrese el estado: ");
    fgets(equipo.estado, sizeof(equipo.estado),stdin);
    equipo.estado[strcspn(equipo.estado, "\n")] = 0;

    printf("Ingrese el precio: ");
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

void buscar(){
    FILE *archivo;
    Equipo equipo;
    char cod[20];
    int encontrado=0;

    archivo = fopen("equipos.dat","rb");

    if (archivo==NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    printf("Codigos disponibles: \n");

    while(fread(&equipo, sizeof(Equipo), 1, archivo)==1){
        printf("Codigo: %s || Nombre: %s\n",equipo.codigo, equipo.nombre);
    }
    
    rewind(archivo);

    printf("\nIngrese el codigo a buscar: ");
    scanf("%19s", cod);

    while(fread(&equipo, sizeof(Equipo), 1, archivo)==1){
        if(strcmp(equipo.codigo,cod)==0){
            printf("\n --Equipo encontrado--\n");
            printf("\nCodigo: %s\n",equipo.codigo);
            printf("\nNombre: %s\n",equipo.nombre);
            printf("\nMarca: %s\n",equipo.marca);
            printf("\nResponsable: %s\n",equipo.responsable);
            printf("\nEstado: %s\n",equipo.estado);
            printf("\nPrecio: %.2f\n",equipo.precio);

            encontrado=1;
            break;
        }
    }
    
    if (!encontrado){
        printf("\n El equipo con codigo %s no se encontro\n",cod);
    }

    fclose(archivo);
}

void modificar(){
    FILE *archivo;
    Equipo equipo;
    char cod[20];
    int encontrado=0;

    archivo = fopen("equipos.dat","rb+");

    if (archivo==NULL){
        printf("Error al abrir el archivo\n");
        return;
    }

    printf("Codigos disponibles: \n");
    while(fread(&equipo, sizeof(Equipo), 1, archivo)==1){
        printf("Nombre: %s  || Codigo: %s \n",equipo.nombre, equipo.codigo);
    }

    rewind(archivo);
    printf("Ingrese el codigo del equipo a modificar: ");
    scanf("%19s",cod);
    getchar();

    while(fread(&equipo, sizeof(Equipo), 1, archivo)==1){
        if(strcmp(equipo.codigo,cod)==0){
        printf("Ingrese el nuevo nombre: ");
        fgets(equipo.nombre, sizeof(equipo.nombre), stdin);
        equipo.nombre[strcspn(equipo.nombre, "\n")]=0;

        printf("Ingrese la nueva marca: ");
        fgets(equipo.marca, sizeof(equipo.marca), stdin);
        equipo.marca[strcspn(equipo.marca, "\n")] =0;

        printf("Ingrese el nuevo responsable: ");
        fgets(equipo.responsable, sizeof(equipo.responsable), stdin);
        equipo.responsable[strcspn(equipo.responsable, "\n")] = 0;

        printf("Ingrese el nuevo precio: ");
        scanf("%f", &equipo.precio);
        getchar();

        printf("Ingrese el nuevo estado: ");
        fgets(equipo.estado, sizeof(equipo.estado), stdin);
        equipo.estado[strcspn(equipo.estado, "\n")] = 0;
        
        fseek(archivo, -sizeof(Equipo), SEEK_CUR);

        fwrite(&equipo, sizeof(Equipo), 1, archivo);

        printf("Equpo modificado correctamente\n");
        encontrado = 1;
        break;

        }
    }
    
    if (!encontrado){
        printf("No se pudo encontrar un equipo con el codigo %s",cod);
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

    case 3:
        buscar();
        break;

    case 4:
        modificar();
        break;
    }

    } while (opc !=6);

    return 0;
}