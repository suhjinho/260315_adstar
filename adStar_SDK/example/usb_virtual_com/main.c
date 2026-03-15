#include "adstar.h"


extern void boardinit();
extern void usb_isr(void);

/*  usb_uart function.
 int UsbGetCh(U8* buf);
 void UsbUartPutCh(U8 data);
 void UsbUartPuts(U8 *data);
*/

int main()
{	
	BYTE usb_data[64];
    int xfer_len=64;
	
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);	
	debugstring("================================================\r\n");
	debugprintf(" USB Virtual Com.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	usb_init();
	usb_clock_init();	
	
	InitRingBuf_usb();	
	set_interrupt(INTNUM_USB,usb_isr);  
	enable_interrupt(INTNUM_USB,TRUE);   //usb interrupt enable.  usb_isr function on usb_serial.c
	
	U8 data;
	
	while(1)
	{			
		if(UsbGetCh(&data))
		{			
			UsbUartPutCh(data);			
		}		
	}
}
	