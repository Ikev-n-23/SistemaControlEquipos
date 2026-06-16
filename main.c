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

int cadena_vacia(char texto[]){
    int i;
    for(i = 0; texto[i] != '\0'; i++){
        if(texto[i] != ' '){
            return 0; 
        }
    }
    return 1; 
}

void pedir_texto(char texto[], int tam, char mensaje[]){
    do{
        printf("%s", mensaje);
        fgets(texto, tam, stdin);
        texto[strcspn(texto, "\n")] = 0;

        if(cadena_vacia(texto)){
            printf("Este campo no puede estar vacio.\n");
        }

    }while(cadena_vacia(texto));
}

int existe_codigo(char cod[]){
    FILE *archivo = fopen("equipos.dat", "rb");
    Equipo equipo;

    if(archivo == NULL){
        return 0;
    }

    while(fread(&equipo, sizeof(Equipo), 1, archivo) == 1){
        if(strcmp(equipo.codigo, cod) == 0){
            fclose(archivo);
            return 1; 
        }
    }

    fclose(archivo);
    return 0; 
}

void registrar() {
    FILE *archivo;
    Equipo equipo;

    archivo = fopen("equipos.dat", "ab");
    
    if (archivo == NULL) {
        printf("Error al abrir el archivo.\n");
        return;
    }

    do{
    pedir_texto(equipo.codigo, sizeof(equipo.codigo), "Ingrese el codigo: ");

    if(existe_codigo(equipo.codigo)){
        printf("Ese codigo ya existe. Intente otro.\n");
    }
    }while(existe_codigo(equipo.codigo));

    pedir_texto(equipo.marca, sizeof(equipo.marca), "Ingrese la marca: ");
    pedir_texto(equipo.responsable, sizeof(equipo.responsable), "Ingrese el responsable: ");
    pedir_texto(equipo.estado, sizeof(equipo.estado), "Ingrese el estado: ");

    do{
    printf("Ingrese el precio: ");
    scanf("%f", &equipo.precio);

    if(equipo.precio <= 0){
        printf("El precio debe ser mayor que 0.\n");
    }

    }while(equipo.precio <= 0);
    getchar();

    fwrite(&equipo, sizeof(Equipo), 1, archivo);

    fclose(archivo);

    printf("\nEquipo registrado correctamente.\n");
}

void mostrar(){
    FILE *archivo;
    Equipo equipo;

    archivo = fopen("equipos.dat","rb");

    if (archivo==NULL){
        printf("Error al abrir el archivo\n");
        return;
    }
    fseek(archivo, 0, SEEK_END);

    if(ftell(archivo) == 0){
    printf("No hay equipos registrados.\n");
    fclose(archivo);
    return;
    }      

    rewind(archivo);
    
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
    fseek(archivo, 0, SEEK_END);

    if(ftell(archivo) == 0){
        printf("No hay equipos registrados.\n");
        fclose(archivo);
        return;
    }

    rewind(archivo);

    printf("Codigos disponibles: \n");

    while(fread(&equipo, sizeof(Equipo), 1, archivo)==1){
        printf("Codigo: %s || Nombre: %s\n",equipo.codigo, equipo.nombre);
    }
    
    rewind(archivo);

    pedir_texto(cod, sizeof(cod), "Ingrese el codigo del equipo para buscarlo: ");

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

    fseek(archivo, 0, SEEK_END);

    if(ftell(archivo) == 0){
        printf("No hay equipos registrados.\n");
        fclose(archivo);
        return;
    }

    rewind(archivo);

    printf("Codigos disponibles: \n");
    while(fread(&equipo, sizeof(Equipo), 1, archivo)==1){
        printf("Nombre: %s  || Codigo: %s \n",equipo.nombre, equipo.codigo);
    }

    rewind(archivo);
    
    pedir_texto(cod, sizeof(cod), "Ingrese el codigo del equipo a modificar: ");

    while(fread(&equipo, sizeof(Equipo), 1, archivo)==1){
        if(strcmp(equipo.codigo,cod)==0){
        
        pedir_texto(equipo.nombre, sizeof(equipo.nombre), "Ingrese el nuevo nombre: ");
        pedir_texto(equipo.marca, sizeof(equipo.marca), "Ingrese la nueva marca: ");
        pedir_texto(equipo.responsable, sizeof(equipo.responsable), "Ingrese el nuevo responsable: ");
        pedir_texto(equipo.estado, sizeof(equipo.estado), "Ingrese el nuevo estado: ");

        do{
        printf("Ingrese el nuevo precio: ");
        scanf("%f", &equipo.precio);

        if(equipo.precio <= 0){
            printf("El precio debe ser mayor que 0.\n");
        }

        }while(equipo.precio <= 0);
        getchar();
        
        fseek(archivo, -sizeof(Equipo), SEEK_CUR);

        fwrite(&equipo, sizeof(Equipo), 1, archivo);

        printf("Equipo modificado correctamente\n");
        encontrado = 1;
        break;

        }
    }
    
    if (!encontrado){
        printf("No se pudo encontrar un equipo con el codigo %s",cod);
    }
    fclose(archivo);
}

void eliminar(){
    FILE *archivo, *temp;
    Equipo equipo;
    char cod[20];
    int encontrado=0;

    archivo = fopen("equipos.dat","rb");

    if(archivo==NULL){
        printf("Error al abrir el archivo");
        return;
    }

    fseek(archivo, 0, SEEK_END);

    if(ftell(archivo) == 0){
        printf("No hay equipos registrados.\n");
        fclose(archivo);
        return;
    }

    rewind(archivo);

    printf("Codigos disponibles: \n");
    while(fread(&equipo, sizeof(Equipo), 1, archivo)==1){
        printf("Codigo: %s || Nombre: %s\n",equipo.codigo, equipo.nombre);
    }

    rewind(archivo);

    pedir_texto(cod, sizeof(cod), "Ingrese el codigo del equipo a eliminar: ");

    temp = fopen("temp.dat", "wb");

    if(temp == NULL){
        printf("Error al crear archivo temporal\n");
        fclose(archivo);
        return;
    }

    while(fread(&equipo, sizeof(Equipo), 1, archivo) == 1){

        if(strcmp(equipo.codigo, cod) == 0){
            encontrado = 1;
            continue; 
        }

        fwrite(&equipo, sizeof(Equipo), 1, temp);
    }

    fclose(archivo);
    fclose(temp);

    if(encontrado){
        remove("equipos.dat");
        rename("temp.dat", "equipos.dat");
        printf("Equipo eliminado correctamente.\n");
    }
    else{
        remove("temp.dat");
        printf("No se encontro un equipo con el codigo %s\n", cod);
    }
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
        mostrar();
        break;

    case 3:
        buscar();
        break;

    case 4:
        modificar();
        break;

    case 5:
        eliminar();
        break;

    case 6:
        printf("Saliendo del sistema...");
        break;
    default:
        printf("Opcion no valida");
        break;
    }

    } while (opc !=6);

    return 0;
}