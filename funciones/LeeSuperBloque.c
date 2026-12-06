void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup){
	// destinado al comando info
	printf("Bloque %u Bytes\n",psup->s_block_size);
	printf("inodos particion = %u\n",psup->s_inodes_count);
	printf("inodos libres = %u\n",psup->s_free_inodes_count);
	printf("Bloques particion = %u\n",psup->s_blocks_count);
	printf("Bloques libres = %u\n",psup->s_free_blocks_count);
	printf("Primer bloque de datos = %u\n",psup->s_first_data_block);
}