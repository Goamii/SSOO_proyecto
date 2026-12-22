/*
	Programa"Simulación de Sistema Operativo"
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "cabeceras.h"
#include "funciones.h"

#define LONGITUD_COMANDO 100

// enumerados, estructuras, uniones
typedef enum{
	INFO=1,DIR,BYTEMAPS,RENOMBRAR,IMPRIMIR,REMOVER,COPIAR,SALIR,DESCONOCIDO
} orden_e; // EXTRA

// prototipos
void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps); // BYTEMAPS ✓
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

void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos){
	// destinado al comando directorio
	
	// Variables intermedias
	char* nombreFichero = NULL;
	int tamanio_fichero = 0;
	unsigned short int dir_inodo = 0;
	// Formato
	printf("Nombre\tTamaño\tInodo\tBloques\t\n");
	// Tratamiento de datos
	// en i = 0 se encuentra el directorio padre, por lo que no es necesario mostrarlo
	for(int i=1;i<MAX_FICHEROS;i++){
		
		// salta la iteración, pasa a un fichero existente con un inodo
		if (directorio[i].dir_inodo == NULL_INODO) continue;
		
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
			if (inodo->i_nbloque[j] == NULL_BLOQUE) break;
			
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
			comandoValido = (argumentosDisponibles == argumentosNecesarios); // OPTIMIZADO
		break;
		case IMPRIMIR,REMOVER:
			argumentosNecesarios = 1;
			comandoValido = (argumentosDisponibles == argumentosNecesarios); // OPTIMIZADO
		break;
		case RENOMBRAR,COPIAR:
			argumentosNecesarios = 2;
			comandoValido = (argumentosDisponibles == argumentosNecesarios); // OPTIMIZADO
		break;
	}
	
	return comandoValido;
}

orden_e stringAenumerado(char* string){
	
	orden_e elementoEnumerado = DESCONOCIDO;
	
	if(string == NULL){
		return elementoEnumerado;
	}
	
	if(!strcmp(string,"info")){
		elementoEnumerado = INFO;
	}else if(!strcmp(string,"dir")){
		elementoEnumerado = DIR;
	}else if(!strcmp(string,"bytemaps")){
		elementoEnumerado = BYTEMAPS;
	}else if(!strcmp(string,"renombrar")){
		elementoEnumerado = RENOMBRAR;
	}else if(!strcmp(string,"imprimir")){
		elementoEnumerado = IMPRIMIR;
	}else if(!strcmp(string,"remover")){
		elementoEnumerado = REMOVER;
	}else if(!strcmp(string,"copiar")){
		elementoEnumerado = COPIAR;
	}else{
		elementoEnumerado = SALIR;
	}
	
	return elementoEnumerado;
}

void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup){
	// destinado al comando info
	
	printf("Bloque %u Bytes\n",psup->s_block_size);
	printf("inodos particion = %u\n",psup->s_inodes_count);
	printf("inodos libres = %u\n",psup->s_free_inodes_count);
	printf("Bloques particion = %u\n",psup->s_blocks_count);
	printf("Bloques libres = %u\n",psup->s_free_blocks_count);
	printf("Primer bloque de datos = %u\n",psup->s_first_data_block);
}

void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps){
	// destinado al comando bytemaps
	
	// imprimo por pantalla los inodos
	printf("Inodos :")
	for(int i=0;i<MAX_INODOS;i++){
		printf("%hhu ",ext_bytemaps->bmap_inodos[i]);
	}
	printf("\n");
	// imprimo por pantalla los bloques
	printf("Bloques [0-24] :");
	for(int j=0;j<25;j++){
		printf("%hhu ",ext_bytemaps->bmap_bloques[j]);
	}
	printf("\n");
}

int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre){
	// Función invocable en las funciones copiar, renombrar, borrar y copiar
	
	// Variables intermedias
	int nombreExistente = 0; // 0 si no existe, 1 si existe
	int inodoExistente = 0; // 0 si no existe, 1 si existe
	unsigned short int dir_inodo = 0;
	int indiceDirectorio = 0;
	int bloqueExistente = 0; // 0 si no existe, 1 si existe
	// recorro el directorio entero para encontrar coincidencias con su nombre
	for (int i=0;i<MAX_FICHEROS;i++){
		if(!strcasecmp(directorio[i].dir_nfich,nombre)){
			nombreExistente = 1;
			if((dir_inodo = directorio[i].dir_inodo) != NULL_INODO && dir_inodo<=MAX_INODOS){
				inodoExistente = 1;
				indiceDirectorio = i;
			}
			i = MAX_FICHEROS; // se acaba el bucle para ahorrar iteraciones
		}
	}
	if(!nombreExistente || !inodoExistente){
		printf("ERROR: Fichero %s no encontrado\n",nombre);
		return NULL_INODO;
	}
	// Compruebo la existencia de algún bloque de datos asociado al fichero
	if(inodos->blq_inodos[dir_inodo].i_nbloque[0] != NULL_BLOQUE) bloqueExistente = 1;
	// con las 3 condiciones recogidas, ahora sí compruebo si la operación es correcta
	if(nombreExistente && inodoExistente && bloqueExistente){
		return indiceDirectorio; 
	}else{
		printf("ERROR: Fichero %s no encontrado\n",nombre);
		return NULL_INODO;
	} 
}

int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo){
	// destinado al comando renombrar
	
	// Variables intermedias
	int numeroDirectorio = 0;
	// Busco el fichero para poder renombrarlo
	if( (numeroDirectorio = BuscaFich(directorio,inodos,nombreantiguo)) != NULL_INODO
		&& (strlen(nombrenuevo)<LEN_NFICH) ){
		directorio[numeroDirectorio].dir_nfich = nombrenuevo;
	}else if( strlen(nombrenuevo)<LEN_NFICH ){
		printf("ERROR: Fichero %s no encontrado\n",nombre);
		return NULL_INODO; // especifica el tipo de error sobre fichero no encontrado
	}else{
		printf("ERROR: Fichero con nombre más largo de lo permitido length<%d\n",LEN_NFICH);
		return LEN_NFICH; // especifica el tipo de error en este caso por la longitud del nombre
	}
}

void GrabarDatos(EXT_DATOS *memdatos, FILE *fich){
	// Variables procedurales
	EXT_DATOS datosfich[MAX_BLOQUES_PARTICION];
	// obtengo los datos del fichero
	fread(datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fich);
	// sobreescribo los datos actualizados de la estructura de proceso memdatos a los datos obtenidos del fichero
	memcpy((EXT_DATOS *)&datosfich[4],memdatos,MAX_BLOQUES_DATOS*SIZE_BLOQUE);
	// Actualizo los datos del fichero
	fwrite(datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fich);
}
