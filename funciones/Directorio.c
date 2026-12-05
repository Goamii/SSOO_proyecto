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