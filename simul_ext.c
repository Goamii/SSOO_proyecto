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
	 if(fent==NULL){
		printf("ERROR: Archivo no encontrado\n");
		return 1;
	 }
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
			 
			 i = ComprobarComando(comando,orden,argumento1,argumento2);
			 
			 if(i==1){
				 printf("ERROR: Comando ilegal [bytemaps,copy,dir,info,imprimir,rename,remove,salir]\n");
			 }else if(i==2){
				 printf("ERROR: Demasiados argumentos para este comando\n");
			 }else if(i==3){
				 printf("ERROR: No hay suficientes argumentos para este comando\n");
			 }
		 } while(i!=0);
		 
		 if(strcmp(orden,"info")==0){
			 LeeSuperBloque(&ext_superblock);
			 continue;
		 }
		 
		 if(strcmp(orden,"bytemaps")==0){
			 Printbytemaps(&ext_bytemaps);
			 continue;
		 }
	     
		 if (strcmp(orden,"dir")==0) {
            Directorio(directorio,&ext_blq_inodos);
            continue;
         }
		 
		 if (strcmp(orden,"rename")==0) {
            if(Renombrar(directorio,&ext_blq_inodos,argumento1,argumento2)!=0){
				continue;
			}
         }
		 
		 if (strcmp(orden,"imprimir")==0) {
            Imprimir(directorio,&ext_blq_inodos, memdatos, argumento1);
            continue;
         }
		 
		 if (strcmp(orden,"remove")==0) {
            if(Borrar(directorio, &ext_blq_inodos, &ext_bytemaps, &ext_superblock, argumento1, fent)!=0){
				continue;
			}
         }
		 
		 if (strcmp(orden,"copy")==0) {
            if(Copiar(directorio, &ext_blq_inodos, &ext_bytemaps, &ext_superblock, memdatos, argumento1, argumento2, fent)!=0){
				continue;
			}
			grabardatos=1;
         }
		 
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
		return -1; //no hay comando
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
				return 2; //Hay demasiados argumentos
			}
		}
	}
	
	if(strcmp(orden,"info")==0 || strcmp(orden,"bytemaps")==0 || strcmp(orden,"dir")==0 || strcmp(orden,"salir")==0){
		if(argumento1[0]=='\0'){
			return 0;
		}else{
			return 2;
		}
	}
	
	if(strcmp(orden,"imprimir")==0 || strcmp(orden,"remove")==0){
		if(argumento1[0]!='\0' && argumento2[0]=='\0'){
			return 0;
		}else if(argumento1[0]=='\0'){
			return 3;//Muy pocos argumentos
		}else if(argumento2[0]!='\0'){
			return 2;
		}
	}
	
	if(strcmp(orden,"rename")==0 || strcmp(orden,"copy")==0){
		if(argumento1[0]!='\0' && argumento2[0]!='\0'){
			return 0;
		}else{
			return 3;//Muy pocos argumentos
		}
	}
	
	return 1;//Comando ilegal
}

void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps){
	printf("Inodos: ");
	for(int i=0; i<MAX_INODOS; i++){
		printf("%d ", ext_bytemaps->bmap_inodos[i]);
	}
	printf("\nBloques [0-25]: ");
	for(int i=0; i<25; i++){
		printf("%d ", ext_bytemaps->bmap_bloques[i]);
	}
	printf("\n");
}

void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup){
	printf("Bloque %d Bytes\n", psup->s_block_size);
	printf("inodos particion = %d\n", psup->s_inodes_count);
	printf("inodos libres = %d\n", psup->s_free_inodes_count);
	printf("Bloques particion = %d\n", psup->s_blocks_count);
	printf("Bloques libres = %d\n", psup->s_free_blocks_count);
	printf("Primer bloque de datos = %d\n", psup->s_first_data_block);
}

int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre){
	
	//Evitamos revisar el directorio raíz
	for(int i=1; i<MAX_FICHEROS; i++){
		if(directorio[i].dir_inodo!=NULL_INODO){
			if(strcmp(directorio[i].dir_nfich,nombre)==0){
				return i;//Si lo encuentra devuelve la entrada en el directorio
			}
		}
	}
	
	return -1;//si no lo ha encontrado devuelve -1
}
void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos){
	//No se debe mostrar la entrada del directorio raíz, es decir la entrada 0 del directorio, por lo que el bucle empieza en 1  
	for(int i=1; i<MAX_FICHEROS; i++){
		if(directorio[i].dir_inodo!=NULL_INODO){
			printf("%s\ttamanio:%d\tinodo:%d bloques:", directorio[i].dir_nfich, inodos->blq_inodos[directorio[i].dir_inodo].size_fichero, directorio[i].dir_inodo);
			for(int j=0; j<MAX_NUMS_BLOQUE_INODO; j++){
				if(inodos->blq_inodos[directorio[i].dir_inodo].i_nbloque[j]!=NULL_BLOQUE){
					printf(" %d",inodos->blq_inodos[directorio[i].dir_inodo].i_nbloque[j]);
				}
			}
			printf("\n");
		}
	}
}

int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo){
	
	int entradaNombre=BuscaFich(directorio, inodos, nombreantiguo);
	
	if(entradaNombre == -1){
		printf("ERROR: Fichero %s no encontrado\n", nombreantiguo);
		return 1;
	}
	if(BuscaFich(directorio, inodos, nombrenuevo)>=0){
		printf("ERROR: El fichero %s ya existe\n", nombrenuevo);
		return 1;
	}
	
	strcpy(directorio[entradaNombre].dir_nfich,nombrenuevo);
	
	return 0;
}


int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_DATOS *memdatos, char *nombre){
	
	int entrada=BuscaFich(directorio,inodos,nombre);
	
	if(entrada==-1){
		printf("ERROR: Fichero %s no encontrado\n", nombre);
		return 1;
	}
	
	int inodo=directorio[entrada].dir_inodo;
	
	for(int i=0; i<MAX_NUMS_BLOQUE_INODO; i++){
		int bloque=inodos->blq_inodos[inodo].i_nbloque[i];
		if(bloque!=NULL_BLOQUE){
			int bloqueDatos=bloque-PRIM_BLOQUE_DATOS;//Esto es necesario porque memdatos guarda los bloques empezando por el primer bloque de datos, es decir el 4
			printf("%s", memdatos[bloqueDatos].dato);
		}
	}
	
	printf("\n");
	
	return 0;
}
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock, char *nombre,  FILE *fich){
	
	int entrada=BuscaFich(directorio,inodos,nombre);
	
	if(entrada==-1){
		printf("ERROR: Fichero %s no encontrado\n", nombre);
		return 1;
	}
	
	int inodo=directorio[entrada].dir_inodo;
	//0 en el bytemap de inodos
	ext_bytemaps->bmap_inodos[inodo]=0;
	
	//0 en el bytemap de bloques, y NULL_BLOQUE en todos los bloques del inodo
	for(int i=0; i<MAX_NUMS_BLOQUE_INODO; i++){
		int bloque=inodos->blq_inodos[inodo].i_nbloque[i];
		if(bloque!=NULL_BLOQUE){
			ext_bytemaps->bmap_bloques[bloque]=0;
			inodos->blq_inodos[inodo].i_nbloque[i]=NULL_BLOQUE;
			(ext_superblock->s_free_blocks_count)++;
		}
	}
	//tamaño del fichero es 0
	inodos->blq_inodos[inodo].size_fichero=0;
	//eliminar la entrada del directorio, poniendo un string vacío en el nombre y el valor NULL_INODO en el número de inodo
	directorio[entrada].dir_inodo=NULL_INODO;
	strcpy(directorio[entrada].dir_nfich,"\0");
	(ext_superblock->s_free_inodes_count)++;
	
	return 0;
}
int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock, EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino,  FILE *fich){
	
	int entrada=BuscaFich(directorio, inodos, nombreorigen);
	
	if(entrada == -1){
		printf("ERROR: Fichero %s no encontrado\n", nombreorigen);
		return 1;
	}
	if(BuscaFich(directorio, inodos, nombredestino)>=0){
		printf("ERROR: El fichero %s ya existe\n", nombredestino);
		return 1;
	}
	
	int inodoOrigen=directorio[entrada].dir_inodo;
	int inodoDestino=-1;
	
	for(int i=0; i<MAX_INODOS; i++){
		if(ext_bytemaps->bmap_inodos[i]==0){
			inodoDestino=i;
			break;
		}
	}
	
	if(inodoDestino==-1){
		printf("ERROR no ha inodos libres\n");
		return 1;
	}
	
	//Ocupar el primer inodo libre
	ext_bytemaps->bmap_inodos[inodoDestino]=1;
	(ext_superblock->s_free_inodes_count)--;
	inodos->blq_inodos[inodoDestino].size_fichero=inodos->blq_inodos[inodoOrigen].size_fichero;
	
	//Bloques y datos
	for(int i=0; i<MAX_NUMS_BLOQUE_INODO; i++){
		inodos->blq_inodos[inodoDestino].i_nbloque[i]=NULL_BLOQUE;
		if(inodos->blq_inodos[inodoOrigen].i_nbloque[i]!=NULL_BLOQUE){
			for(int j=PRIM_BLOQUE_DATOS; j<MAX_BLOQUES_PARTICION; j++){
				if(ext_bytemaps->bmap_bloques[j]==0){
					inodos->blq_inodos[inodoDestino].i_nbloque[i]=j;
					ext_bytemaps->bmap_bloques[j]=1;
					(ext_superblock->s_free_blocks_count)--;
					memcpy(memdatos[j-PRIM_BLOQUE_DATOS].dato,memdatos[inodos->blq_inodos[inodoOrigen].i_nbloque[i]-PRIM_BLOQUE_DATOS].dato, SIZE_BLOQUE);
					break;
				}
			}
		}
	}
	
	//Entrada
	for(int i=1; i<MAX_FICHEROS; i++){
		if(directorio[i].dir_inodo==NULL_INODO){
			directorio[i].dir_inodo=inodoDestino;
			strcpy(directorio[i].dir_nfich,nombredestino);
			break;
		}
	}
	
	return 0;
}
void Grabarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich){
	
	//Grabar inodos (bloque 2)
	fseek(fich, 2*SIZE_BLOQUE,0);
	fwrite(inodos,SIZE_BLOQUE,1,fich);
	
	//Grabar directorio (bloque 3)
	fseek(fich, 3*SIZE_BLOQUE,0);
	fwrite(directorio,SIZE_BLOQUE,1,fich);
}
void GrabarByteMaps(EXT_BYTE_MAPS *ext_bytemaps, FILE *fich){
	fseek(fich, SIZE_BLOQUE,0);
	fwrite(ext_bytemaps,SIZE_BLOQUE,1,fich);
}
void GrabarSuperBloque(EXT_SIMPLE_SUPERBLOCK *ext_superblock, FILE *fich){
	fseek(fich, 0,0);
	fwrite(ext_superblock,SIZE_BLOQUE,1,fich);
}
void GrabarDatos(EXT_DATOS *memdatos, FILE *fich){
	fseek(fich, PRIM_BLOQUE_DATOS*SIZE_BLOQUE,0);
	fwrite(memdatos,SIZE_BLOQUE,MAX_BLOQUES_DATOS,fich);
}
