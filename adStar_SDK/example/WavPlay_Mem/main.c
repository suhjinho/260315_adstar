
#include "adStar.h"
void boardinit();
extern const unsigned char System_On_wav[];
extern unsigned int System_On_wav_len ;
int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR Wave Play.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	sound_init();
	WAVE* pWave;
	while(1)
	{
		pWave = sound_loadwavp(System_On_wav,System_On_wav_len);
		sound_play(pWave);
		while(sound_isplay(pWave));
		sound_release(pWave);
	}
	return (0);
}
