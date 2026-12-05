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
void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps);
int ComprobarComando(char *strcomando, char *orden, char *argumento1, char *argumento2);
orden_e stringAenumerado(char* string); // función EXTRA
void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup); // INFO ?
int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, 
              char *nombre);
void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos);
int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, 
              char *nombreantiguo, char *nombrenuevo);
int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, 
             EXT_DATOS *memdatos, char *nombre)
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           char *nombre,  FILE *fich);
int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,
           EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,
           EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino,  FILE *fich);
void Grabarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich);
void GrabarByteMaps(EXT_BYTE_MAPS *ext_bytemaps, FILE *fich);
void GrabarSuperBloque(EXT_SIMPLE_SUPERBLOCK *ext_superblock, FILE *fich);
void GrabarDatos(EXT_DATOS *memdatos, FILE *fich);

int main(){
	char comando[LONGITUD_COMANDO]; // es un array, ya de por sí es un puntero
	char orden[LONGITUD_COMANDO];
	char argumento1[LONGITUD_COMANDO];
	char argumento2[LONGITUD_COMANDO];
	 
	int i,j = 0;
	unsigned long int m = 0;
    EXT_SIMPLE_SUPERBLOCK ext_superblock;
    EXT_BYTE_MAPS ext_bytemaps;
    EXT_BLQ_INODOS ext_blq_inodos;
    EXT_ENTRADA_DIR directorio[MAX_FICHEROS];
    EXT_DATOS memdatos[MAX_BLOQUES_DATOS];
    EXT_DATOS datosfich[MAX_BLOQUES_PARTICION];
    int entradadir = 0;
    int grabardatos = 0;
	int errorComando = 0;
    FILE *fent;
     
    // Lectura del fichero completo de una sola vez
    ...
     
    fent = fopen("particion.bin","r+b");
    fread(&datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fent);    
     
     
    memcpy(&ext_superblock,(EXT_SIMPLE_SUPERBLOCK *)&datosfich[0], SIZE_BLOQUE);
    memcpy(&directorio,(EXT_ENTRADA_DIR *)&datosfich[3], SIZE_BLOQUE);
    memcpy(&ext_bytemaps,(EXT_BLQ_INODOS *)&datosfich[1], SIZE_BLOQUE);
    memcpy(&ext_blq_inodos,(EXT_BLQ_INODOS *)&datosfich[2], SIZE_BLOQUE);
    memcpy(&memdatos,(EXT_DATOS *)&datosfich[4],MAX_BLOQUES_DATOS*SIZE_BLOQUE);
     
    // Bucle de tratamiento de comandos
    for (;;){
		do {
			if(errorComando>0){
				printf("ERROR: Comando ilegal [bytemap,copiar,dir,info,imprimir,renombrar,
						remover,salir]\n");
			}
		printf (">> ");
		fflush(stdin); // limpia el buffer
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
        // Escritura de metadatos en comandos rename, remove, copy     
        Grabarinodosydirectorio(&directorio,&ext_blq_inodos,fent);
        GrabarByteMaps(&ext_bytemaps,fent);
        GrabarSuperBloque(&ext_superblock,fent);
        if (grabardatos) GrabarDatos(&memdatos,fent);
        grabardatos = 0;
        //Si el comando es salir se habrán escrito todos los metadatos
        //faltan los datos y cerrar
        if (strcmp(orden,"salir")==0){
			GrabarDatos(&memdatos,fent);
            fclose(fent);
            return 0;
        }
    }
}

void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos){
	// Variables intermedias
	char* nombreFichero = NULL;
	int tamanio_fichero = 0;
	unsigned short int dir_inodo = 0;
	// Formato
	printf("Nombre\tTamaño\tInodo\tBloques\t\n");
	// Tratamiento de datos
	// en i = 0 se encuentra el directorio padre, por lo que no es necesario mostrarlo
	for(int i=1;i<MAX_FICHEROS;i++)){
		
		// salta la iteración, pasa a un fichero existente con un inodo
		if (directorio[i].dir_inodo == 0xFFFF) continue;
		
		// Obtengo el nombre de fichero
		nombreFichero = (char*)malloc(sizeof(directorio[i].dir_nfich));
		strcpy(nombreFichero,directorio[i].dir_nfich);
		// obtengo la dirección del i-nodo
		dir_inodo = directorio[i].dir_inodo;
		// Obtengo su tamaño
		tamanio_fichero = inodos->blq_inodos[dir_inodo].size_fichero;
		
		// Imprimo los campos de datos de los ficheros
		printf("%s\ttamaño:%d\tInodo:%u\tbloques: ",
		nombreFichero,
		tamanio_fichero,
		dir_inodo);
		// Imprimo todos los bloques disponibles asociados al fichero
		for (int j=0;j<MAX_NUMS_BLOQUE_INODO;j++){
			if (inodo->i_nbloque[j] == 0xFFFF) break;
			
			printf("%hu ", inodos->blq_inodos[dir_inodo].i_nbloque[j]);
		}
		printf("\n");
	
		// Reinicio todos los valores
		free(nombreFichero);
		nombreFichero = NULL;
		tamanio_fichero = 0;
		dir_inodo = 0;
		
	}
}

int ComprobarComando(char *strcomando, char *orden, char *argumento1, char *argumento2){
	
	// info no necesita argumentos
	// dir no necesita argumentos
	// bytemap no necesita argumentos
	// renombrar necesita dos argumentos
	// imprimir necesita un argumento
	// remover necesita un argumento
	// copiar necesita dos argumentos
	// salir no necesita argumentos
	int comandoValido = 0; // 0 si NO es válido y 1 si es válido
	// el comando será válido siempre y cuando la cantidad de argumentos 
	// con el respectivo orden se correspondan;
	int argumentosNecesarios = 0;
	int argumentosDisponibles = 0;
	int existenciaDeOrden = 0; // 0 si NO existe y 1 si existe
	
	// Variables intermedias
	char *ordenTEMP = NULL;
	char *argumento1TEMP = NULL;
	char *argumento2TEMP = NULL;
	// Parseo la orden
	ordenTEMP = strtok(strcomando," ");
	if(ordenTEMP != NULL && stringAenumerado(ordenTEMP) != DESCONOCIDO) existenciaDeOrden = 1;
	if(existenciaDeOrden) strcpy(orden,ordenTEMP); else return comandoValido;
	// Parseo el argumento1
	argumento1TEMP = strtok(NULL," ");
	if(argumento1TEMP != NULL && stringAenumerado(argumento1TEMP) != DESCONOCIDO) argumentosDisponibles++;
	if(argumentosDisponibles == 1) strcpy(argumento1,argumento1TEMP);
	// Parseo el argumento2
	argumento2TEMP = strtok(NULL," ");
	if(argumento2TEMP != NULL && stringAenumerado(argumento2TEMP) != DESCONOCIDO) argumentosDisponibles++;
	if(argumentosDisponibles == 2) strcpy(argumento2,argumento2TEMP);
	// compruebo si hay más de 2 argumentos disponibles
	if(strtok(NULL," ") != NULL) return comandoValido;
	// compruebo si corresponden la cantidad de argumentos disponibles con los necesarios
	switch(stringAenumerado(orden)){
		case INFO,DIR,BYTEMAP,SALIR:
			argumentosNecesarios = 0;
			if(argumentosDisponibles == argumentosNecesarios) comandoValido = 1;
		break;
		case IMPRIMIR,REMOVER:
			argumentosNecesarios = 1;
			if(argumentosDisponibles == argumentosNecesarios) comandoValido = 1;
		break;
		case RENOMBRAR,COPIAR:
			argumentosNecesarios = 2;
			if(argumentosDisponibles == argumentosNecesarios) comandoValido = 1;
		break;
	}
	
	return comandoValido;
}

orden_e stringAenumerado(char* string){
	
	orden_e elementoEnumerado = DESCONOCIDO;
	
	if(!strcasecmp(string,"INFO")){
		elementoEnumerado = INFO;
	}else if(!strcasecmp(string,"DIR")){
		elementoEnumerado = DIR;
	}else if(!strcasecmp(string,"BYTEMAP")){
		elementoEnumerado = BYTEMAP;
	}else if(!strcasecmp(string,"RENOMBRAR")){
		elementoEnumerado = RENOMBRAR;
	}else if(!strcasecmp(string,"IMPRIMIR")){
		elementoEnumerado = IMPRIMIR;
	}else if(!strcasecmp(string,"REMOVER")){
		elementoEnumerado = REMOVER;
	}else if(!strcasecmp(string,"COPIAR")){
		elementoEnumerado = COPIAR;
	}else{
		elementoEnumerado = SALIR;
	}
	
	return elementoEnumerado;
}