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

	res = f_opendir(&dir, path);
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
				char dirname[_MAX_LFN+1];
				if(fn[0]!='.')
				{
					sprintf(dirname,"%s/%s",path,fn);
					print_files(dirname);
				}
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
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR NAND Program.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	//nand_set_cfg(0x1111);
	//nandrwtest();
	
	FATFS fs;
	f_mount(DRIVE_NAND,&fs);
	print_files("0:");
	
	while(1);
	return 0;
}
