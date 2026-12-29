#ifndef _SMS_H_
#define _SMS_H_

#include <stdint.h>

enum {
    DISPLAY_NTSC        = 0,
    DISPLAY_PAL         = 1
};

/* SMS context */
typedef struct
{
    uint8_t wram[0x2000];
    uint8_t paused;
    uint8_t save;
    uint8_t territory;
    uint8_t console;
    uint8_t display;
    uint8_t fm_detect;
    uint8_t use_fm;
    uint8_t memctrl;
    uint8_t ioctrl;
    struct {
        uint8_t pdr;      /* Parallel data register */
        uint8_t ddr;      /* Data direction register */
        uint8_t txdata;   /* Transmit data buffer */
        uint8_t rxdata;   /* Receive data buffer */
        uint8_t sctrl;    /* Serial mode control and status */
    } sio;
    struct {
        int type;
    } device[2];
} sms_t;

/* Global data */
extern sms_t sms;

extern uint8_t dummy_write[0x400];

/* Function prototypes */
void sms_init(void);
void sms_reset(void);
void sms_mapper_w(int address, int data);
int sms_irq_callback(int param);

#endif /* _SMS_H_ */
