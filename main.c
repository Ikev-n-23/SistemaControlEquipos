#include <stdio.h>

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

    } while (opc !=6);

    return 0;
}