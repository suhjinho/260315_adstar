#include "adStar.h"

extern void usb_clock_hostinit();
extern void boardinit();

BOOL USB_MEMORY_IN = 0;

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
	debugprintf("adStar USB Host Program.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	FATFS fs;
	f_mount(DRIVE_USBHOST,&fs);	
	f_chdrive(DRIVE_USBHOST);
	
	usb_clock_hostinit();	
	
	if(!UsbHostInit())
		debugprintf("USB Host Init Fail~~\r\n");	

	while(1)
	{
		switch(USB_MEMORY_IN)
		{
			case 0:	// Check USB Memory connected.			
				if(GetUsbStorageDetected()) 
				{
				debugprintf("USB Memory Detected!\r\n");								
				f_mount(DRIVE_USBHOST,&fs);				
				USB_MEMORY_IN = 1;
				}
				break;
			case 1:	// Print file info.
				print_files("2:");	
				USB_MEMORY_IN = 2;
				break;
			case 2:	// Check USB Memory removed.					
				if(GetUsbStorageRemoved()) 
				{  
					f_mount(DRIVE_USBHOST,0);	
					debugprintf("usb storage is removed!!!!!!!!!\r\n");		
					USB_MEMORY_IN = 0;
				}
				break;			
		}		
	}
	
	while(1);
	return 0;
}
