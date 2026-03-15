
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

char* readfile(char* fname,int* len)
{
	FIL fp;
	int size;
	char* pngbuf;
	U32 nRead;
	FRESULT res = f_open(&fp,fname,FA_READ|FA_OPEN_EXISTING);
	if( res != FR_OK )
	{
		debugprintf("Cannot open : %s\r\n", fname);
		return 0;
	}
	size = f_size(&fp);
	pngbuf=malloc(size);
	if(pngbuf==0)
		return 0;
	f_read(&fp,pngbuf,size,&nRead);
	f_close(&fp);
	*len=size;
	return pngbuf;
}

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
	print_files("0:wav");
	sound_init();
	WAVE* pWave;
	while(1)
	{
		
		pWave = sound_loadwav("wav/Touch.wav");
		sound_play(pWave);
		while(sound_isplay(pWave));
		sound_release(pWave);
		
		pWave = sound_loadwav("wav/System_On.wav");
		sound_play(pWave);
		while(sound_isplay(pWave));
		sound_release(pWave);
		
		pWave = sound_loadwav("wav/01.wav");
		sound_play(pWave);
		while(sound_isplay(pWave));
		sound_release(pWave);

		pWave = sound_loadwav("wav/02.wav");
		sound_play(pWave);
		while(sound_isplay(pWave));
		sound_release(pWave);
		
		pWave = sound_loadwav("wav/03.wav");
		sound_play(pWave);
		while(sound_isplay(pWave));
		sound_release(pWave);
		
	}
	return (0);
}
