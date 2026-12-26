/*
    loadrom.c --
    File loading and management.
*/

#include "shared.h"

int load_rom()
{
    int size;

    if(cart.rom)
    {
        free(cart.rom);
        cart.rom = NULL;
    }

	FILE *fd = NULL;

	fd = fopen("Sonic the Hedgehog 2 (UE) [!].sms", "rb");
	if(!fd) return 0;

	/* Seek to end of file, and get size */
	fseek(fd, 0, SEEK_END);
	size = ftell(fd);
	fseek(fd, 0, SEEK_SET);

	cart.rom = malloc(size);
	if(!cart.rom) return 0;
	fread(cart.rom, size, 1, fd);

	fclose(fd);

    /* Don't load games smaller than 16K */
    if(size < 0x4000) return 0;

    /* Take care of image header, if present */
    if((size / 512) & 1)
    {
        size -= 512;
        memmove(cart.rom, cart.rom + 512, size);
    }

    cart.pages = (size / 0x4000);
    cart.crc = crc32(0L, cart.rom, size);

    uint8_t *temprom = malloc(size * sizeof(uint8_t));
    memcpy(temprom, cart.rom, size);
    sha1(cart.sha1, temprom, size);
    free(temprom);

    /* Assign default settings (US NTSC machine) */
    sms.display     = DISPLAY_NTSC;
    sms.territory   = TERRITORY_EXPORT;

    system_assign_device(PORT_A, DEVICE_PAD2B);
    system_assign_device(PORT_B, DEVICE_PAD2B);

    return 1;
}
