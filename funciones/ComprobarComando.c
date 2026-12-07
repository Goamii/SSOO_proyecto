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