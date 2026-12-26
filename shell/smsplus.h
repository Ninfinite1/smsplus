#ifndef _SMSPLUS_H
#define _SMSPLUS_H

typedef struct {
	int video_scale;
	int audio_rate;
	int audio_fmtype;
	int misc_region;
	int misc_ffspeed;
} settings_t;

settings_t *smsp_settings_ptr();

#endif
