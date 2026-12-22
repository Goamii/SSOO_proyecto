/*
	Programa"Simulación de Sistema Operativo"
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "cabeceras.h"

#define LONGITUD_COMANDO 100

// enumerados, estructuras, uniones
typedef enum{
	INFO=1,DIR,BYTEMAP,RENOMBRAR,IMPRIMIR,REMOVER,COPIAR,SALIR,DESCONOCIDO
} orden_e; // EXTRA

// prototipos
void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps); // BYTEMAP ✓
int ComprobarComando(char *strcomando, char *orden, char *argumento1, char *argumento2); // ✓
orden_e stringAenumerado(char* string); // función EXTRA ✓
void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup); // INFO ? ✓
int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, 
              char *nombre); // función invocada en función copiar, renombrar y borrar ✓
void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos); // ✓
int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, 
              char *nombreantiguo, char *nombrenuevo); // ✓
int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, 
             EXT_DATOS *memdatos, char *nombre); // IMPRIMIR
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           char *nombre,  FILE *fich);
int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino,  FILE *fich);
// Funciones que sirven para la escritura de metadatos
void Grabarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich);
void GrabarByteMaps(EXT_BYTE_MAPS *ext_bytemaps, FILE *fich);
void GrabarSuperBloque(EXT_SIMPLE_SUPERBLOCK *ext_superblock, FILE *fich);
void GrabarDatos(EXT_DATOS *memdatos, FILE *fich); // ✓

int main(){
	char comando[LONGITUD_COMANDO]; // es un array, ya de por sí es un puntero
	char orden[LONGITUD_COMANDO];
	char argumento1[LONGITUD_COMANDO];
	char argumento2[LONGITUD_COMANDO];
	 
	int i,j = 0;
	// cuál es el uso de declarar otro parámetro dedicado para iterar ? // solo hay un bucle con uso de dicho parámetro
	unsigned long int m = 0; // Para qué sirve ?
    EXT_SIMPLE_SUPERBLOCK ext_superblock;
    EXT_BYTE_MAPS ext_bytemaps;
    EXT_BLQ_INODOS ext_blq_inodos;
    EXT_ENTRADA_DIR directorio[MAX_FICHEROS];
    EXT_DATOS memdatos[MAX_BLOQUES_DATOS];
    EXT_DATOS datosfich[MAX_BLOQUES_PARTICION];
    int entradadir = 0; // para qué sirve ?
    int grabardatos = 0; // para qué sirve ?
	int errorComando = 0;
    FILE *fent;
     
    // Lectura del fichero completo de una sola vez
    ...
    
    fent = fopen("particion.bin","r+b");
    fread(&datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fent); // parámetro mal aplicado
    
    
    memcpy(&ext_superblock,(EXT_SIMPLE_SUPERBLOCK *)&datosfich[0], SIZE_BLOQUE);
    memcpy(directorio,(EXT_ENTRADA_DIR *)&datosfich[3], SIZE_BLOQUE); 
	// al introducir el parámetro directorio no hace falta aplicarle el &, ya es una dirección de memoria
    memcpy(&ext_bytemaps,(EXT_BLQ_INODOS *)&datosfich[1], SIZE_BLOQUE); // Cast mal hecho, debería ser (EXT_BYTE_MAPS *)
    memcpy(&ext_blq_inodos,(EXT_BLQ_INODOS *)&datosfich[2], SIZE_BLOQUE);
    memcpy(memdatos,(EXT_DATOS *)&datosfich[4],MAX_BLOQUES_DATOS*SIZE_BLOQUE);
	// mismo caso que copiar el directorio
     
    // Bucle de tratamiento de comandos
    for (;;){ // hasta cuánto dura el bucle ? // para ello sería mejor utilizar un while
		do {
			if(errorComando>0){
				printf("ERROR: Comando ilegal [bytemap,copiar,dir,info,imprimir,renombrar,");
				printf("remover,salir]\n");
			}
		printf (">> ");
		fflush(stdin); // limpia el buffer de la terminal
		fgets(comando, LONGITUD_COMANDO, stdin);
		errorComando++;
		// Separar el comando en orden, argumento1, argumento2
		} while (ComprobarComando(comando,orden,argumento1,argumento2));
		errorComando = 0;
		// utilizar switch-case para designar las distintas instrucciones para los respectivos comandos
	    if (strcmp(orden,"dir")==0) {
            Directorio(directorio,&ext_blq_inodos);
            continue;
            }
        ...
        // Escritura de metadatos en comandos renombrar, remover, copiar    
        Grabarinodosydirectorio(&directorio,&ext_blq_inodos,fent);
		// parámetro mal aplicado no hace falta indicarle su dirección de memoria al directorio
        GrabarByteMaps(&ext_bytemaps,fent);
        GrabarSuperBloque(&ext_superblock,fent);
        if (grabardatos) GrabarDatos(&memdatos,fent); // parámetro mal aplicado
        grabardatos = 0;
        //Si el comando es salir se habrán escrito todos los metadatos
        //faltan los datos y cerrar
        if (strcmp(orden,"salir")==0){
			GrabarDatos(&memdatos,fent); // parámetro mal aplicado
            fclose(fent);
            return 0;
        }
    }
}