
#include "adstar.h"

static WAVE* wav_fail;
static WAVE* wav_ok;
static WAVE* wav_touch;
static WAVE* wav_systemon;
static WAVE* wav_key;         

void snd_key()
{
	sound_stop(wav_key);
	sound_play(wav_key);
}

void snd_fail()
{
	sound_stop(wav_fail);
	sound_play(wav_fail);
}
void snd_ok()
{
	sound_stop(wav_ok);
	sound_play(wav_ok);
}
void snd_touch()
{
	sound_stop(wav_touch);
	sound_play(wav_touch);
}
void snd_systemon()
{
	sound_stop(wav_systemon);
	sound_play(wav_systemon);
}

void demo_sound_init()
{
	wav_systemon = sound_loadwav("wav/System_On.wav");
	wav_fail= sound_loadwav("wav/Fail.wav");
	wav_ok= sound_loadwav("wav/OK.wav");
	wav_touch= sound_loadwav("wav/Touch.wav");
	wav_key = sound_loadwav("weather/key.wav");
}
