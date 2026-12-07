void GrabarDatos(EXT_DATOS *memdatos, FILE *fich){
	// Variables procedurales
	EXT_DATOS datosfich[MAX_BLOQUES_PARTICION];
	// obtengo los datos del fichero
	fread(datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fich);
	// sobreescribo los datos actualizados de la estructura de proceso a los datos obtenidos del fichero
	memcpy((EXT_DATOS *)&datosfich[4],memdatos,MAX_BLOQUES_DATOS*SIZE_BLOQUE);
	// Actualizo los datos del fichero
	fwrite(datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fich);
}