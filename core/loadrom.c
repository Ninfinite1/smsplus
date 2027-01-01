/*
    loadrom.c --
    File loading and management.
*/

#include "shared.h"

int load_rom()
{
	FILE *fd = NULL;

	fd = fopen("s2.sms", "rb");
	if(!fd) return 0;

	rom = malloc(524288);
	if(!rom) return 0;
	fread(rom, 524288, 1, fd);

	fclose(fd);

    return 1;
}
