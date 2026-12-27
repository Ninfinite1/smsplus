#ifndef AUDIO_H
#define AUDIO_H

#define BUFSIZE 6400
#define CHANNELS 2

typedef struct aq_t {
    uint32_t front; // Front of the queue
    uint32_t rear; // Rear of the queue
    uint32_t qsize; // Size of the queue
    uint32_t bsize; // Size of the buffer
    int16_t *buffer; // Pointer to the buffer
} aq_t;

extern int audio_rate;

void audio_init();
void audio_deinit();
void audio_push();

#endif
