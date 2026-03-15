#include "adStar.h"

extern void usb_clock_hostinit();
extern void boardinit();

BOOL USB_MEMORY_IN = 0;

//#define SOURCE_NAND

BOOL get_filename(char* buf,int num)
{
	FRESULT res;
	FILINFO fno;
	DIR dir;	
	char *fn;
	int fcnt = 0;	
#if _USE_LFN
	static char lfn[_MAX_LFN+1];
	fno.lfname = lfn;
	fno.lfsize = sizeof(lfn);
#endif

	char* path = "";
	
	res = f_opendir(&dir, path);
	if (res == FR_OK) {		
		for (;;) {
			res = f_readdir(&dir, &fno);
			if (res != FR_OK || fno.fname[0] == 0) break;
#if _USE_LFN
			fn = *fno.lfname ? fno.lfname : fno.fname;
#else
			fn = fno.fname;
#endif
			if (fno.fattrib & AM_DIR) {
				
			} else {
				if(fcnt==num)
				{
					strcpy(buf,fn);
					return TRUE;
				}
				fcnt++;
				if(fcnt>num)
					break;
			}
		}
	}
	
	return FALSE;
}

U32 get_filecount(char* path)
{
	FRESULT res;
	FILINFO fno;
	DIR dir;		
	int fcnt = 0;	
	
#if _USE_LFN
	static char lfn[_MAX_LFN+1];
	fno.lfname = lfn;
	fno.lfsize = sizeof(lfn);
#endif
	
	res = f_opendir(&dir, path);
	if (res == FR_OK) {		
		for (;;) {
			res = f_readdir(&dir, &fno);
			if (res != FR_OK || fno.fname[0] == 0) break;

			if (fno.fattrib & AM_DIR) {
				
			} else {				
				fcnt++;				
			}
		}
	}
	
	return fcnt;
}

int main()
{		
	boardinit();

	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("adStar USB memory copy.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	FATFS fs;
	FATFS fs2;
	f_mount(DRIVE_USBHOST,&fs);	
	f_mount(DRIVE_NAND,&fs2);	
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
			case 1:	
				{
#ifdef SOURCE_NAND
						f_chdrive(DRIVE_NAND);
#else
						f_chdrive(DRIVE_USBHOST);
#endif
					int file_count = get_filecount("/");					
					char filename[20];
					int count = 0;
					char* file_data = NULL;
					int filesize = 0;	
					int nRead;
					int nWrite;
					FIL  fp;
					int res;					
					memset(filename,0,20);
										
					for(count=0;count<file_count;count++)						
					{				
#ifdef SOURCE_NAND
						f_chdrive(DRIVE_NAND);
#else
						f_chdrive(DRIVE_USBHOST);
#endif
						get_filename(filename,count);													
						res = f_open(&fp,filename,FA_READ|FA_OPEN_EXISTING);
						filesize = f_size(&fp);
						file_data = malloc(filesize);
						res = f_read(&fp,file_data,filesize,&nRead);
						f_close(&fp);
						
#ifdef SOURCE_NAND
						f_chdrive(DRIVE_USBHOST);						
#else
						f_chdrive(DRIVE_NAND);
#endif
						res = f_open(&fp,filename,FA_WRITE|FA_CREATE_ALWAYS);
						res = f_write(&fp,file_data,filesize,&nWrite);
						f_close(&fp);
						
						free(file_data);
						
						debugprintf("%d / %d  %s \r\n",count+1,file_count,filename);
					}					
					debugstring("file copy done!\r\n");
					USB_MEMORY_IN = 2;
				}								
				break;			
			case 2:				
				if(GetUsbStorageRemoved()) {  // usb memory가 remove됐는지 확인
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
