#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "cabeceras.h"

#define LONGITUD_COMANDO 100

void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps);
int ComprobarComando(char *strcomando, char *orden, char *argumento1, char *argumento2);
void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup);
int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre);
void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos);
int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo);
int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_DATOS *memdatos, char *nombre);
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock, char *nombre,  FILE *fich);
int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock, EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino,  FILE *fich);
void Grabarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich);
void GrabarByteMaps(EXT_BYTE_MAPS *ext_bytemaps, FILE *fich);
void GrabarSuperBloque(EXT_SIMPLE_SUPERBLOCK *ext_superblock, FILE *fich);
void GrabarDatos(EXT_DATOS *memdatos, FILE *fich);

int main(){
	 char comando[LONGITUD_COMANDO];
	 char orden[LONGITUD_COMANDO];
	 char argumento1[LONGITUD_COMANDO];
	 char argumento2[LONGITUD_COMANDO];
	 
	 int i,j;
	 unsigned long int m;
     EXT_SIMPLE_SUPERBLOCK ext_superblock; //Guarda los datos generales de la partición (Bloque 0 o superbloque)
     EXT_BYTE_MAPS ext_bytemaps; //Guarda los dos arrays de bytes que marcan qué bloques y qué inodos están libres (0) u ocupados (1)
     EXT_BLQ_INODOS ext_blq_inodos; //Guarda la tabla de inodos (tamaño de cada fichero y hasta 7 números de bloque de datos por inodo)
     EXT_ENTRADA_DIR directorio[MAX_FICHEROS]; //Array con las entradas del directorio (nombre del fichero y número de inodo asociado)
     EXT_DATOS memdatos[MAX_BLOQUES_DATOS]; //Array con los bloques de datos de la partición donde vive el contenido real de los ficheros
     EXT_DATOS datosfich[MAX_BLOQUES_PARTICION]; //Buffer temporal donde se vuelca de golpe la partición completa al leerla del archivo
     int entradadir;
     int grabardatos=0;
     FILE *fent;
     
     // Lectura del fichero completo de una sola vez
     //...
     
     fent = fopen("particion.bin","r+b");
     fread(datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fent);    
     
     
     memcpy(&ext_superblock,(EXT_SIMPLE_SUPERBLOCK *)&datosfich[0], SIZE_BLOQUE);
     memcpy(directorio,(EXT_ENTRADA_DIR *)&datosfich[3], sizeof(directorio));
     memcpy(&ext_bytemaps,(EXT_BYTE_MAPS *)&datosfich[1], SIZE_BLOQUE);
     memcpy(&ext_blq_inodos,(EXT_BLQ_INODOS *)&datosfich[2], SIZE_BLOQUE);
     memcpy(memdatos,(EXT_DATOS *)&datosfich[4],MAX_BLOQUES_DATOS*SIZE_BLOQUE);
     
     // Bucle de tratamiento de comandos
     for (;;){
		 do {
			 printf (">> ");
			 fflush(stdin);
			 fgets(comando, LONGITUD_COMANDO, stdin);
		 } while (ComprobarComando(comando,orden,argumento1,argumento2) !=0);
	     
		 if (strcmp(orden,"dir")==0) {
            Directorio(directorio,&ext_blq_inodos);
            continue;
         }
         //...
		 
		 
         // Escritura de metadatos en comandos rename, remove, copy     
         Grabarinodosydirectorio(directorio,&ext_blq_inodos,fent);
         GrabarByteMaps(&ext_bytemaps,fent);
         GrabarSuperBloque(&ext_superblock,fent);
         if (grabardatos){
			 GrabarDatos(memdatos,fent);
			grabardatos = 0;
		 }
           
         //Si el comando es salir se habrán escrito todos los metadatos
         //faltan los datos y cerrar
         if (strcmp(orden,"salir")==0){
            GrabarDatos(memdatos,fent);
            fclose(fent);
            return 0;
         }
     }
}

int ComprobarComando(char *strcomando, char *orden, char *argumento1, char *argumento2){
	
	orden[0] = '\0';
    argumento1[0] = '\0';
    argumento2[0] = '\0';
	
	char* token = strtok (strcomando, " \n");
	
	if(token == NULL){
		return 1; //no hay comando
	}
	strcpy(orden,token);
	
	token = strtok (NULL, " \n");
	
	if(token != NULL){
		strcpy(argumento1,token);
		token = strtok (NULL, " \n");
		
		if(token != NULL){
			strcpy(argumento2,token);
			token = strtok (NULL, " \n");
			if(token != NULL){
				return 1; //Hay demasiados argumentos
			}
		}
	}
	
	if(strcmp(orden,"info")==0 || strcmp(orden,"bytemaps")==0 || strcmp(orden,"dir")==0 || strcmp(orden,"salir")==0){
		if(argumento1[0]=='\0'){
			return 0;
		}
	}
	
	if(strcmp(orden,"imprimir")==0 || strcmp(orden,"remove")==0){
		if(argumento1[0]!='\0' && argumento2[0]=='\0'){
			return 0;
		}
	}
	
	if(strcmp(orden,"rename")==0 || strcmp(orden,"copy")==0){
		if(argumento1[0]!='\0' && argumento2[0]!='\0'){
			return 0;
		}
	}
	
	return 1;
}

void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps){
	
}

void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup){
	
}
int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre){
	
}
void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos){
	
}
int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo){
	
}
int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_DATOS *memdatos, char *nombre){
	
}
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock, char *nombre,  FILE *fich){
	
}
int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock, EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino,  FILE *fich){
	
}
void Grabarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich){
	
}
void GrabarByteMaps(EXT_BYTE_MAPS *ext_bytemaps, FILE *fich){
	
}
void GrabarSuperBloque(EXT_SIMPLE_SUPERBLOCK *ext_superblock, FILE *fich){
	
}
void GrabarDatos(EXT_DATOS *memdatos, FILE *fich){
	
}