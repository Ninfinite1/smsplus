
#ifndef _SYSTEM_H_
#define _SYSTEM_H_

#define PALETTE_SIZE        0x20

/* Mask for removing unused pixel data */
#define PIXEL_MASK          0x1F

/* These can be used for 'input.pad[]' */
#define INPUT_UP            0x00000001
#define INPUT_DOWN          0x00000002
#define INPUT_LEFT          0x00000004
#define INPUT_RIGHT         0x00000008
#define INPUT_BUTTON2       0x00000010
#define INPUT_BUTTON1       0x00000020


/* User input structure */
typedef struct
{
    uint32_t pad[2];
} input_t;

/* Global variables */
extern uint8_t *rom;         /* Game rom data */
extern input_t input;       /* Controller input */

/* Function prototypes */
void system_frame();
void system_init(void);
void system_shutdown(void);
void system_reset(void);

#endif /* _SYSTEM_H_ */
