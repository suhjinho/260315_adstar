#include "adstar.h"
#include "stk_board.h"

#define FAT_APP_TYPE DRIVE_NAND
//#define FAT_APP_TYPE DRIVE_SDCARD

#undef CONFIG_USBHOST 
#define CONFIG_USBHOST  0

//for code size
#undef CONFIG_CODE_PAGE
#define CONFIG_CODE_PAGE 437
#include "../../lib_src/fatfs/option/ccsbcs.c"
#include "../../lib_src/fatfs/diskio.c"
#include "../../lib_src/fatfs/ff.c"
#include "../../lib_src/sdcard.c"

#if CONFIG_USBHOST == 1

#include "../../lib_src/nandctrl.c"
#include "../../lib_src/usb_host/usb_host.c"
#include "../../lib_src/usb_host/usb_ohci.c"
#include "../../lib_src/usb_host/usb_storage.c"

#else

#include "../../lib_src/nandctrl.c"

#endif

void boardinit();
void RSP_Run();
void mass_storage_main();

static void bin_execute_fat()
{
	FATFS fs;
	FIL f;
#if CONFIG_USBHOST == 1
	f_mount(DRIVE_USBHOST,&fs);	
	f_chdrive(DRIVE_USBHOST);	
	usb_clock_hostinit();		
	if(!UsbHostInit())
		debugprintf("USB Host Init Fail~~\r\n");		
	while(1)
	{
		if(GetUsbStorageDetected()) 
		{
			debugprintf("USB Memory Detected!\r\n");								
			break;
		}
	}
	debugprintf("USB Memory Detected!\r\n");								
	debugstring("Execute Mode,Run boot.bin from USB FAT \r\n");	
#else
#if	FAT_APP_TYPE == DRIVE_NAND
	f_mount(DRIVE_NAND,&fs);
	debugstring("Execute Mode,Run boot.bin from NAND FAT \r\n");
#else
	f_mount(DRIVE_SDCARD,&fs);
	f_chdrive(DRIVE_SDCARD);
	debugstring("Execute Mode,Run boot.bin from SDCARD FAT \r\n");
#endif
#endif
	U32* buf = (U32* )0x20000000;
	if(FR_OK!= f_open(&f,"boot.bin",FA_READ|FA_OPEN_EXISTING))
	{
		debugstring("failed to found boot.bin\r\n");
		while(1);
	}
	int fsize = f_size(&f);
	U32 nRead;
	f_read(&f,buf,fsize,&nRead);
	f_close(&f);
	dcache_invalidate_way();
	void (*entryfp)();
	entryfp = (void(*)())buf[0]; 
	debugprintf("startfp : %#x\r\n",entryfp);
	entryfp();
}

#if CONFIG_USBHOST == 1                                     // use USB Host.
	#define FLASH_APP_OFFSET  (1024*4*28)     // download address 0x1C000
#else
	#define FLASH_APP_OFFSET  (1024*4*20)     // download address 0x14000
#endif

static void bin_execute()
{
	void (*entryfp)();
	debugstring("Execute Mode,Run boot.bin from FLASH \r\n");
	memcpy((void*)0x20000000,(void*)FLASH_APP_OFFSET,(512*1024)-FLASH_APP_OFFSET);
	dcache_invalidate_way();
	entryfp = (void(*)())*(U32*)0x20000000; 
	debugprintf("startfp : %#x\r\n",entryfp);
	entryfp();
}

int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR bootloader Program.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

#ifdef STK_20   // Use STK Board Version 2.0
	*R_GPIDIR(0)=0x3;//mode switch   
	int mode = ((*R_GPILEV(0)))&3;   
#else
	*R_GPIDIR(0)=0xC;//mode switch   
	int mode = ((*R_GPILEV(0))>>2)&3;   
#endif

	switch(mode)
	{
	case 0: //execute mode
		bin_execute();
		break;
	case 1:
		usb_clock_init();
		mass_storage_main();
		break;
	case 2:
		RSP_Run();
		break;
	case 3:
		debugstring("User Define Mode \r\n");
		bin_execute_fat();
		break;
	}
	PRINTLINE;
	while(1);
	return 0;
}
