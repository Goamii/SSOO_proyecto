void Printbytemaps(EXT_BYTE_MAPS *ext_bytemaps){
	// destinado al comando bytemaps
	
	// imprimo por pantalla los inodos
	printf("Inodos :")
	for(int i=0;i<MAX_INODOS;i++){
		printf("%hhu ",ext_bytemaps->bmap_inodos[i]);
	}
	printf("\n");
	// imprimo por pantalla los bloques
	printf("Bloques [0-25] :");
	for(int j=0;i<25;j++){
		printf("%hhu ",ext_bytemaps->bmap_bloques[j]);
	}
	printf("\n");
}