#include <stdio.h>

#define MINIAUDIO_IMPLEMENTATION
#define MA_NO_PULSEAUDIO
#define MA_NO_JACK
#define MA_NO_AAUDIO
#define MA_NO_OPENSL
#define MA_NO_WEBAUDIO
#define MA_NO_DECODING
#define MA_NO_STDIO
#include "miniaudio.h"

#include "shared.h"

#include "audio.h"

int audio_rate;

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static ma_device madevice;
static int16_t audiobuf[BUFSIZE];

static aq_t aq = {0};

static inline void aq_enq(int16_t *data, size_t size) {
    // Don't overflow the buffer
    while (aq.qsize >= aq.bsize - (size + 1)) {
        //fprintf(stderr, "Audio Queue full!\n");
    }
    // Lock before adding new data
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < size; i++) { // Populate the queue
        aq.buffer[aq.rear] = data[i];
        aq.rear = (aq.rear + 1) % aq.bsize;
        aq.qsize++;
    }
    pthread_mutex_unlock(&mutex);
}

static inline int16_t aq_deq() {
    if (aq.qsize == 0) {
        //fprintf(stderr, "Audio Queue underflow!\n");
        return 0;
    }
    int16_t sample = aq.buffer[aq.front];
    aq.front = (aq.front + 1) % aq.bsize;
    aq.qsize--;
    return sample;
}

static void ma_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    (void)pInput; // Don't take input

    if (aq.qsize < frameCount * CHANNELS) { return; }

    pthread_mutex_lock(&mutex);
    int16_t *out = (int16_t*)pOutput;
    for (int i = 0; i < frameCount * CHANNELS; i++) {
        out[i] = aq_deq();
    }
    pthread_mutex_unlock(&mutex);
}

void audio_init_ma() {
    // Set up "config" for playback
    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.pDeviceID = NULL; // NULL for default
    config.playback.format = ma_format_s16; // signed 16-bit integers
    config.playback.channels = CHANNELS; // SMS is stereo
    config.sampleRate = audio_rate;
    config.dataCallback = ma_callback;
    config.pUserData = NULL;

    // Init hardware device
    if (ma_device_init(NULL, &config, &madevice) != MA_SUCCESS) {
        fprintf(stderr, "Failed to open playback device.\n");
    }
    else {
        fprintf(stdout, "Audio: %s, %dHz\n", madevice.playback.name, audio_rate);
    }

    if (ma_device_start(&madevice) != MA_SUCCESS) {
        fprintf(stderr, "Failed to start playback device.\n");
        ma_device_uninit(&madevice);
    }
}

void audio_init() {
    // First build the queue
    aq.front = 0;
    aq.rear = 0;
    aq.qsize = 0;
    aq.bsize = (audio_rate / 60) * 8 * CHANNELS; // hardcoded 8 frames
    aq.buffer = (int16_t*)malloc(sizeof(int16_t) * aq.bsize);
    memset(aq.buffer, 0, sizeof(int16_t) * aq.bsize);
    memset(audiobuf, 0, BUFSIZE * sizeof(int16_t));

    audio_init_ma();
}

void audio_deinit() {
    // Deinitialize audio
    ma_device_uninit(&madevice);
    if (aq.buffer) { free(aq.buffer); }
}

void audio_push() {
    // Interleave the channels
    for (int i = 0; i < ((audio_rate / 60) * CHANNELS); i++) {
        audiobuf[i * 2] = snd.output[1][i];
        audiobuf[i * 2 + 1] = snd.output[0][i];
    }
    aq_enq(audiobuf, (audio_rate / 60) * CHANNELS);
}
