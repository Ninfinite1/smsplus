/*
    sms.c --
    Sega Master System console emulation.
*/
#include "shared.h"

/* SMS context */
sms_t sms;

uint8_t dummy_write[0x400];

void writemem_mapper_sega(int offset, int data)
{
    cpu_writemap[offset >> 10][offset & 0x03FF] = data;
    if(offset >= 0xFFFC)
        sms_mapper_w(data);
}

void sms_init(void)
{
    z80_init();

    sms_reset();

    /* Assign mapper */

    cpu_writemem16 = writemem_mapper_sega;

    /* Initialize console emulation */
    cpu_writeport16 = sms_port_w;
    cpu_readport16 = sms_port_r;
}

void sms_reset(void)
{
    int i;


    z80_reset(NULL);
    z80_set_irq_callback(sms_irq_callback);

    /* Clear SMS context */

    sms.paused      = 0x00;
    sms.fm_detect   = 0x00;
    sms.memctrl     = 0xAB;
    sms.ioctrl      = 0xFF;

    for(i = 0x00; i <= 0x2F; i++)
    {
        cpu_readmap[i]  = &rom[(i & 0x1F) << 10];
    }

    for(i = 0x30; i <= 0x3F; i++)
    {
        cpu_readmap[i] = &sms.wram[(i & 0x07) << 10];
        cpu_writemap[i] = &sms.wram[(i & 0x07) << 10];
    }
}


void sms_mapper_w(int data)
{
    /* Calculate ROM page index */
    uint8_t page = (data % 32);

    for(int i = 0x20; i <= 0x2F; i++)
    {
        cpu_readmap[i] = &rom[(page << 14) | ((i & 0x0F) << 10)];
    }
}




int sms_irq_callback(int param)
{
    return 0xFF;
}



