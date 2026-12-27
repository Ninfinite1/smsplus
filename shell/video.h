#ifndef _SMSPVIDEO_H
#define _SMSPVIDEO_H

#define VIDEO_WIDTH_SMS 256
#define VIDEO_HEIGHT_SMS 192

void smsp_video_create_buffer();
uint8_t *smsp_video_pixels_ptr();

void ogl_init();
void ogl_render();
void ogl_deinit();

#endif
