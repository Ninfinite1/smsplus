/*
    loadrom.c --
    File loading and management.
*/

#include "shared.h"

int load_rom()
{
    if(cart.rom)
    {
        free(cart.rom);
        cart.rom = NULL;
    }

	FILE *fd = NULL;

	fd = fopen("s2.sms", "rb");
	if(!fd) return 0;

	cart.rom = malloc(524288);
	if(!cart.rom) return 0;
	fread(cart.rom, 524288, 1, fd);

	fclose(fd);

    /* Assign default settings (US NTSC machine) */
    sms.display     = DISPLAY_NTSC;

    return 1;
}
