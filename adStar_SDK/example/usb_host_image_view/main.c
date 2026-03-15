#include "adStar.h"

extern void usb_clock_hostinit();
extern void boardinit();

BOOL USB_MEMORY_IN = 0;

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
	debugprintf("adStar USB JPG image view.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	FATFS fs;
	f_mount(DRIVE_USBHOST,&fs);	
	f_chdrive(DRIVE_USBHOST);
	
	crtc_clock_init();
	lcdon();

	SURFACE* frame = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);
	
	setframebuffer(frame);	
	set_draw_target(frame);
	draw_rectfill(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(0,0,0));	
	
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
					int file_count = get_filecount("");									
					char filename[20];								
					int count = 0;					
					int filename_len = 0;							
					memset(filename,0,20);
					SURFACE* surface;
					
					while(1)
					{						
						get_filename(filename,count);																			
						count++;
						if(count>=file_count)
							count = 0;
						filename_len = strlen(filename);
						debugprintf("file name : %s\r\n",filename);
						if(strcmp(".jpg",filename + filename_len - 4) == 0 || strcmp(".JPG",filename + filename_len - 4) == 0)
						{							
							surface = loadjpg(filename);						
							
							if(GetUsbStorageRemoved())   // usb memory가 remove됐는지 확인
							{ 
								if(surface)
									release_surface(surface);
								f_mount(DRIVE_USBHOST,0);	
								debugprintf("usb storage is removed!!!!!!!!!\r\n");		
								USB_MEMORY_IN = 0;
								break;
							}
							
							if(surface->w < 800 && surface->h < 480)
							{
								int x = (800 - surface->w) / 2;
								int y = (480 - surface->h) / 2;
								
								draw_rectfill(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(0,0,0));
								draw_surface(surface,x,y);							
							}		
							else
							{
								draw_surface(surface,0,0);							
							}
							release_surface(surface);
						}
						else
						{						
							if(GetUsbStorageRemoved())   // usb memory가 remove됐는지 확인
							{ 
								f_mount(DRIVE_USBHOST,0);	
								debugprintf("usb storage is removed!!!!!!!!!\r\n");		
								USB_MEMORY_IN = 0;
								break;
							}
						}			
						
					}					
				}								
				break;			
		}		
	}
	
	while(1);
	return 0;
}
