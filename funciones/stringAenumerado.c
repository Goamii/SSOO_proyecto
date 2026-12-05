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