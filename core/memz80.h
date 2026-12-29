
#ifndef _MEMZ80_H_
#define _MEMZ80_H_

/* Function prototypes */
uint8_t z80_read_unmapped(void);
void sms_port_w(uint16_t port, uint8_t data);
uint8_t sms_port_r(uint16_t port);


#endif /* _MEMZ80_H_ */
