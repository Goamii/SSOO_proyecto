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