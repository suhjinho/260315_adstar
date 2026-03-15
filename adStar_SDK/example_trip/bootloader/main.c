
#include "adstar.h"

void boardinit();
void RSP_Run();

#define FLASH_APP_OFFSET  (1024*4*20) 
static void bin_execute()
{
	void (*entryfp)();
	debugprintf("Execute Mode,Run from FLASH(%#x) \r\n",FLASH_APP_OFFSET);
	debugprintf("binary copy from %#x to 0x20000000\r\n",FLASH_APP_OFFSET);
	memcpy((void*)0x20000000,(void*)FLASH_APP_OFFSET,(512*1024)-FLASH_APP_OFFSET);
	dcache_invalidate_way();
	entryfp = (void(*)())*(U32*)0x20000000; 
	debugprintf("start function : %#x\r\n",entryfp);
	if((U32)entryfp != -1)
		entryfp();
	debugstring("invalid start address\r\n");
}

int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("adStar bootloader(trip-board) Program.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	*R_GPIDIR(0)=0x3;//mode switch
	int mode = (*R_GPILEV(0))&3;

	switch(mode)
	{
	case 2: 
		RSP_Run();
		break;
	case 3://execute mode, 
		bin_execute();
		break;
	default:
		debugprintf("undefined mode(%d)\r\n",mode);
		break;
	}
	while(1);
	return 0;
}
