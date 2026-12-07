int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo){
	// Variables intermedias
	int numeroDirectorio = 0;
	// Busco el fichero para poder renombrarlo
	if( (numeroDirectorio = BuscaFich(directorio,inodos,nombreantiguo)) != NULL_INODO
		&& (strlen(nombrenuevo)<LEN_NFICH) ){
		directorio[numeroDirectorio].dir_nfich = nombrenuevo;
	}else if( strlen(nombrenuevo)<LEN_NFICH ){
		printf("ERROR: Fichero %s no encontrado\n",nombre);
		return NULL_INODO;
	}else{
		printf("ERROR: Fichero con nombre más largo de lo permitido length<%d",LEN_NFICH);
		return LEN_NFICH;
	}
}