#ifndef _SMS_H_
#define _SMS_H_

#include <stdint.h>

enum {
    MAPPER_NONE         = 0,
    MAPPER_SEGA         = 1,
    MAPPER_CODIES       = 2,
    MAPPER_KOREA        = 3,
    MAPPER_KOREA2       = 4
};

enum {
    DISPLAY_NTSC        = 0,
    DISPLAY_PAL         = 1
};

enum {
    FPS_NTSC        = 60,
    FPS_PAL         = 50
};

enum {
    CLOCK_NTSC        = 3579545,
    CLOCK_PAL         = 3579545
};

enum {
    TERRITORY_DOMESTIC  = 0,
    TERRITORY_EXPORT    = 1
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
extern uint8_t dummy_read[0x400];

/* Function prototypes */
void sms_init(void);
void sms_reset(void);
void sms_shutdown(void);
void sms_mapper_w(int address, int data);
int sms_irq_callback(int param);

#endif /* _SMS_H_ */
