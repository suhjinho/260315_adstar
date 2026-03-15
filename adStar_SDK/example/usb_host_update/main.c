#include "adStar.h"

extern void usb_clock_hostinit();
extern void boardinit();

BOOL USB_MEMORY_IN = 0;

int main()
{		
	boardinit();

	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("adStar USB memory Update.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	FATFS fs_nand;
	FATFS fs_usb;
	f_mount(DRIVE_NAND,&fs_nand);	
	f_mount(DRIVE_USBHOST,&fs_usb);	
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
				f_mount(DRIVE_USBHOST,&fs_usb);				
				USB_MEMORY_IN = 1;				
				}
				break;
			case 1:	// Copy boot.bin file. USB Memory -> NAND Flash.			
				{					
					FIL fp;
					int size;
					char* databuf;
					U32 nRead;
					U32 nWrite;					
					FRESULT res;
					
					debugstring("Copy boot.bin file.\r\n");
					
					// file read in USB memory stick
					res = f_open(&fp,"boot.bin",FA_READ|FA_OPEN_EXISTING);  
					if( res != FR_OK )
					{
						DEBUGPRINTF("Cannot open : %s\r\n", "boot.bin");
						break;
					}
					size = f_size(&fp);	
					databuf=malloc(size);
					if(databuf==0)
						break;
					f_read(&fp,databuf,size,&nRead);
					f_close(&fp);	
					
					// file write in NAND Flash.
					f_chdrive(DRIVE_NAND);					
					res = f_open(&fp,"boot.bin",FA_WRITE|FA_CREATE_ALWAYS);					
					if( res != FR_OK )
					{
						DEBUGPRINTF("Cannot create : %s\r\n", "boot.bin");
						break;
					}		
					f_write(&fp,databuf,size,&nWrite);
					f_close(&fp);						
					
					f_chdrive(DRIVE_USBHOST);						
					USB_MEMORY_IN = 2;
					debugstring("Done.\r\n");
				}				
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
	
	return 0;
}
