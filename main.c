#include <stdio.h>
#include <stdlib.h>
#include "pila.h"
#include <string.h>
#define DIMENSION 50

typedef struct {
 int id;
 char nombreSector[30];
 float comisionesPorVenta;
 int sueldoBasicoDelSector;
}stSector;

typedef struct {
 char dni[10];
 char nombreYapellido[40];
 stSector sector;
 int montoVendido;
}stVendedor;

int cargarVendedores(stVendedor vendedor[], int dimension, char nombreArchivo[], int validos);
int buscarIdSector(char nombreArchivo[], int id, stSector *sectorEncontrado);
void mostrarVendedoresInverso(stVendedor vendedor[], int validos);
void filtroPilas(stVendedor vendedor[], Pila *ropa, Pila *calzado, int validos);
void pasarArregloArchivos(char nombreArchivo[], int validos, stVendedor vendedor[]);
void mostrarArchivoRecursivo(FILE *archivo);
void recursivoArchivo(char nombreArchivo[]);
int buscarYModificarArchivo(char nombreArchivo[], char dni[], char nombreYApellido[]);
stVendedor *arregloDinamico(char nombreArchivo[], int *validos, char sectorElegido[]);

int main()
{
    stVendedor vendedores[DIMENSION];

    int validos = cargarVendedores(vendedores, DIMENSION, "vendedores.dat", 0);
    mostrarVendedoresInverso(vendedores, validos);
    Pila ropa;
    inicpila(&ropa);
    Pila calzado;
    inicpila(&calzado);
    filtroPilas(vendedores, &ropa, &calzado, validos);
    pasarArregloArchivos("vendedores.dat", validos, vendedores);
    recursivoArchivo("vendedores.dat");
    char dni[10];
    printf("Ingrese el dni a buscar: ");
    scanf(" %9[^\n]", dni);
    char nombreYapelldio[40];
    printf("Ingrese el nombre y apellido a modificar: ");
    scanf(" %39[^\n]", nombreYapelldio);
    int flag = buscarYModificarArchivo("alumnos.dat", dni, nombreYapelldio);
    if(flag == 1){
        printf("Nombre y apellido modificado correctamente.");
        recursivoArchivo("vendedores.dat");
    }
    else{
        printf("El DNI ingresado no existe.");
    }
    char sector[20];
    printf("Ingrese un sector: ");
    scanf(" %19[^\n]", sector);
    int validosDinamico;
    stVendedor *dinamico = arregloDinamico("vendedores.dat", &validosDinamico, sector);
    mostrarVendedoresInverso(dinamico, validosDinamico);




    return 0;
}

stVendedor cargarVendedor(char nombreArchivo[]){

    stVendedor vendedor;
    int encontrado;

    printf("Ingrese su dni: ");
    scanf(" %9[^\n]", vendedor.dni);
    printf("Ingrese el nombre y apellido del vendedor: ");
    scanf(" %39[^\n]", vendedor.nombreYapellido);
    do{
        printf("Ingrese el id del sector: ");
        scanf("%d", &vendedor.sector.id);
        encontrado = buscarIdSector(nombreArchivo, vendedor.sector.id, &vendedor.sector);
        if(encontrado == 0){
            printf("ID no encontrado, ingrese nuevamente el id.");
        }

    }
    while(encontrado == 0);
    printf("Ingrese el monto vendido: ");
    scanf("%d", &vendedor.montoVendido);
    return vendedor;
}

int buscarIdSector(char nombreArchivo[], int id, stSector *sectorEncontrado){

    stSector sector;
    int flag = 0;
    FILE *archivo = fopen(nombreArchivo, "rb");
    if(archivo != NULL){
        while(flag == 0 && fread(&sector, sizeof(stSector), 1, archivo)){
            if(sector.id == id){
                *sectorEncontrado = sector;
                flag = 1;
            }
        }

    fclose(archivo);
    }

    return flag;
}

int cargarVendedores(stVendedor vendedor[], int dimension, char nombreArchivo[], int validos){

    char seguir = 's';
    for(; validos < dimension && seguir == 's'; validos++){

        vendedor[validos] = cargarVendedor(nombreArchivo);
        printf("Desea ingresar otro vendedor? s/n: ");
        scanf(" %c", &seguir);
    }

    return validos;
}

void mostrarSector(stSector sector){
    printf("%d - %s - %.2f - %d\n", sector.id, sector.nombreSector, sector.comisionesPorVenta, sector.sueldoBasicoDelSector);
}

void mostrarVendedores(stVendedor vendedor){
    printf("%s - %s - %d\n", vendedor.dni, vendedor.nombreYapellido, vendedor.montoVendido);
    mostrarSector(vendedor.sector);
}

void mostrarVendedoresInverso(stVendedor vendedor[], int validos){

    for(int i = validos - 1; i >= 0; i--){
        mostrarVendedores(vendedor[i]);
    }
}

void filtroPilas(stVendedor vendedor[], Pila *ropa, Pila *calzado, int validos){

    for(int i = 0; i < validos; i++){
        if(strcmp(vendedor[i].sector.nombreSector, "ropa") == 0){
            apilar(ropa, vendedor[i].montoVendido);
        }
        else if(strcmp(vendedor[i].sector.nombreSector, "calzado") == 0){
            apilar(calzado, vendedor[i].montoVendido);
        }
    }
}

void pasarArregloArchivos(char nombreArchivo[], int validos, stVendedor vendedor[]){

    FILE *archivo = fopen(nombreArchivo, "ab");
    if(archivo !=  NULL){
        fwrite(vendedor, sizeof(stVendedor), validos, archivo);
        fclose(archivo);
    }
}

void mostrarArchivoRecursivo(FILE *archivo){

    stVendedor vendedor;
    if(fread(&vendedor, sizeof(stVendedor), 1, archivo) > 0){
        mostrarVendedores(vendedor);
        mostrarArchivoRecursivo(archivo);
    }

}

void recursivoArchivo(char nombreArchivo[]){

    FILE *archivo = fopen(nombreArchivo, "rb");
    if(archivo != NULL){
        mostrarArchivoRecursivo(archivo);
        fclose(archivo);
    }

}

int buscarYModificarArchivo(char nombreArchivo[], char dni[], char nombreYApellido[]){

    FILE *archivo = fopen(nombreArchivo, "r+b");
    stVendedor vendedor;
    int flag = 0;
    if(archivo != NULL){

        while(flag == 0 && fread(&vendedor, sizeof(stVendedor), 1, archivo)){

            if(strcmp(vendedor.dni, dni) == 0){
                strcpy(vendedor.nombreYapellido, nombreYApellido);
                fseek(archivo, - sizeof(stVendedor), SEEK_CUR);
                fwrite(&vendedor, sizeof(stVendedor), 1, archivo);
                flag = 1;

            }
        }
        fclose(archivo);
    }
    return flag;
}

int contarArchivo(char nombreArchivo[], char sectorElegido[]){

    FILE *archivo = fopen(nombreArchivo, "rb");
    stVendedor vendedor;
    int contador = 0;
    if(archivo != NULL){

        while(fread(&vendedor, sizeof(stVendedor), 1, archivo)){
            if(strcmp(vendedor.sector.nombreSector, sectorElegido) == 0){
                contador++;
            }
        }
        fclose(archivo);
    }
    return contador;
}

int pasajeArchivoAArreglo(char nombreArchivo[], int dimension, stVendedor vendedores[], char sectorElegido[]){

    FILE *archivo = fopen(nombreArchivo, "rb");
    stVendedor auxVendedores;
    int validos = 0;
    if(archivo != NULL){
        while(validos < dimension && fread(&auxVendedores, sizeof(stVendedor), 1, archivo)){

            if(strcmp(auxVendedores.sector.nombreSector, sectorElegido) == 0){
                vendedores[validos] = auxVendedores;
                validos++;
            }
        }
        fclose(archivo);
    }
    return validos;
}

stVendedor *arregloDinamico(char nombreArchivo[], int *validos, char sectorElegido[]){

    int conteo = contarArchivo(nombreArchivo, sectorElegido);
    stVendedor *dinamico = malloc (conteo * sizeof(stVendedor));
    if(dinamico == NULL){
        *validos = 0;
        return NULL;
    }

    *validos = pasajeArchivoAArreglo(nombreArchivo, conteo, dinamico, sectorElegido);
    return dinamico;
}

