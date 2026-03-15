
#include "adStar.h"
void boardinit();
FRESULT print_files (char* path)
{
	FRESULT res;
	FILINFO fno;
	DIR dir;
	int i;
	char *fn;
#if _USE_LFN
	static char lfn[_MAX_LFN+1];
	fno.lfname = lfn;
	fno.lfsize = sizeof(lfn);
#endif

	PRINTLINE;
	res = f_opendir(&dir, path);
	PRINTLINE;
	if (res == FR_OK) {
		i = strlen(path);
		for (;;) {
			res = f_readdir(&dir, &fno);
			if (res != FR_OK || fno.fname[0] == 0) break;
#if _USE_LFN
			fn = *fno.lfname ? fno.lfname : fno.fname;
#else
			fn = fno.fname;
#endif
			if (fno.fattrib & AM_DIR) {
				debugprintf("%s/[D]%s\r\n",path,fn);
			} else {
				debugprintf("%s/%s\t%dbyte\r\n", path, fn,fno.fsize);
			}
		}
	}
	else{
		debugprintf("path(%s) not found\r\n",path);
	}
	return res;
}

int main()
{
	WAVE* pWavemp3;
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR MP3 Play.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	FATFS fs;
	f_mount(DRIVE_NAND,&fs);
	print_files("0:mp3");

	sound_init();
//	sound_vol(230);
	
	char fname[128];

	while(1)
	{
		int i;
		for(i=1;i<8;i++)
		{
			sprintf(fname,"mp3/%02d.mp3",i);
			debugprintf("%s\r\n",fname);
			pWavemp3 = sound_loadmp3(fname);
			if(sound_play(pWavemp3)==FALSE)
			{
				debugprintf("Failed to play %s \r\n",fname);
				sound_release(pWavemp3);
			}
			else
			{
				debugprintf("%s : playing \r\n",fname);
				while(sound_isplay(pWavemp3));
				sound_release(pWavemp3);
			}
		}
	}
	return (0);
}
