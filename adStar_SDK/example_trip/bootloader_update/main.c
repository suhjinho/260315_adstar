
#include "adstar.h"

void boardinit();
void RSP_Run();


extern const unsigned char bootloader_trip_elf_bin[] ;
extern const unsigned int bootloader_trip_elf_bin_len;

int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("adStar bootloader(trip-board) Update Program.System Clock(%dMhz).\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	int i;
	int sectors = bootloader_trip_elf_bin_len/flash_get_sectorsize();
	if(bootloader_trip_elf_bin_len % flash_get_sectorsize())
		sectors++;
	debugprintf("erase bootloader sectors...\r\n");
	for(i=0;i<sectors;i++)
	{
		debugprintf("%d sector\r\n",i);
		flash_erase_sector(i,1);
	}
	debugstring("update....\r\n");
	flash_write(0,(BYTE*)bootloader_trip_elf_bin,bootloader_trip_elf_bin_len);
	debugstring("completed\r\n");
	while(1);
	return 0;
}
