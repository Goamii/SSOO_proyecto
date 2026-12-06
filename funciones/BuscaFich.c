int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre){
	// Función invocable en las funciones copiar, renombrar, borrar y copiar
	// Variables intermedias
	int nombreExistente = 0; // 0 si no existe, 1 si existe
	int inodoExistente = 0; // 0 si no existe, 1 si existe
	unsigned short int dir_inodo = 0;
	int bloqueExistente = 0; // 0 si no existe, 1 si existe
	// recorro el directorio entero para encontrar coincidencias con su nombre
	for (int i=0;i<MAX_FICHEROS;i++){
		if(!strcasecmp(directorio[i].dir_nfich,nombre)){
			nombreExistente = 1;
			if((dir_inodo = directorio[i].dir_inodo) != NULL_INODO && dir_inodo<=MAX_INODOS) inodoExistente = 1;
			i = MAX_FICHEROS; // se acaba el bucle para ahorrar iteraciones
		}
	}
	if(!nombreExistente || !inodoExistente){
		printf("ERROR: Fichero %s no encontrado\n",nombre);
		return 0;
	}
	// Compruebo la existencia de algún bloque de datos asociado al fichero
	if(inodos->blq_inodos[dir_inodo].i_nbloque[0] != NULL_BLOQUE) bloqueExistente = 1;
	// con las 3 condiciones recogidas, ahora sí compruebo si la operación es correcta
	if(nombreExistente && inodoExistente && bloqueExistente){
		return 1; 
	}else{
		printf("ERROR: Fichero %s no encontrado\n",nombre);
		return 0;
	} 
}