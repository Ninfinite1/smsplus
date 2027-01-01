/*
    memz80.c --
    Z80 port handlers.
*/
#include "shared.h"

void (*cpu_writemem16)(int address, int data);
void (*cpu_writeport16)(uint16_t port, uint8_t data);
uint8_t (*cpu_readport16)(uint16_t port);

void memctrl_w(uint8_t data)
{
    sms.memctrl = data;
}

/*--------------------------------------------------------------------------*/
/* Sega Master System port handlers                                         */
/*--------------------------------------------------------------------------*/

void sms_port_w(uint16_t port, uint8_t data)
{
    port &= 0xFF;

    if(port >= 0xF0)
    {
        switch(port)
        {
            case 0xF0:
                fmunit_write(0, data);
                return;

            case 0xF1:
                fmunit_write(1, data);
                return;

            case 0xF2:
                fmunit_detect_w(data);
                return;
        }
    }

    switch(port & 0xC1)
    {
        case 0x00:
            memctrl_w(data);
            return;

        case 0x01:
            ioctrl_w(data);
            return;

        case 0x40:
        case 0x41:
            psg_write(data);
            return;

        case 0x80:
        case 0x81:
            vdp_write(port, data);
            return;

        case 0xC0:
        case 0xC1:
            return;
    }
}

uint8_t sms_port_r(uint16_t port)
{
    switch(port & 0xC0)
    {
        case 0x40:
            return 0xB0;

        case 0x80:
            return vdp_read();

        case 0xC0:
            return input_r();
    }

    /* Just to please the compiler */
    return -1;
}
