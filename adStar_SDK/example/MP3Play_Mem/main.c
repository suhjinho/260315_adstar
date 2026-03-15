
#include "adStar.h"
void boardinit();


extern const unsigned char System_On_wav[];
extern unsigned int System_On_wav_len ;
extern const unsigned char __01_mp3[];
extern unsigned int __01_mp3_len ;
int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR Wave Play.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	FATFS fs;
	f_mount(DRIVE_NAND,&fs);
	
	sound_init();
	WAVE* pWave;
	while(1)
	{
		pWave = sound_loadmp3p((void*)__01_mp3,__01_mp3_len);
		sound_play(pWave);
		while(sound_isplay(pWave));
		sound_release(pWave);
	}
	return (0);
}
