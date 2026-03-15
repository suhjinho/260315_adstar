#include "adstar.h"
void boardinit();
void lcdon();

const U8 Cfg_Descp[] = {
	0x09,		        // bLength: Size of descriptor
	0x02,				// bDescriptorType: Configuration	
	0x24,0x00,		// wTotalLength: Cfg+Ifc+Class+Ep = 46 bytes
	0x01,				// bNumInterfaces: 1 interface
	0x01,				// bConfigurationValue: 1
	0x00,				// iConfiguration: none
	0x40,				// bmAttributes: Self powered 
	0x32,				// MaxPower: 100mA
	//----------------------------------------------------------------------
	// INTERFACE DESCRIPTOR
	//----------------------------------------------------------------------
	0x09,				// bLength: Size of descriptor
	0x04,				// bDescriptorType: Interface
	0x00,				// bInterfaceNumber: #1
	0x00,				// bAlternateSetting: #0
	0x02,				// bNumEndpoints: 4
	0x00,				// bInterfaceClass: HID-class
	0x00,				// bInterfaceSubClass: none
	0x00,				// bInterfaceProtocol: none
	0x00,				// iInterface: none
	//----------------------------------------------------------------------
	// ENDPOINT 1 DESCRIPTOR  (BULK OUT)
	//----------------------------------------------------------------------
	0x09,				// bLength: Size of descriptor
	0x05,				// bDescriptorType: Endpoint
	0x01,				// bEndpointAddress: OUT, EP1
	0x02,				// bmAttributes: Bulk
	EP1_LEN,0x00,		// wMaxPacketSize: 
	0x01,	            // bInterval: 1ms  , ignored for Bulk
	0x00,0x00,			// ܧ??? ?? dummy L?. WriteEP0֮ߡܭ óخ ?Ң ݱյ? յ?ئ ?ߺ?. 

	//----------------------------------------------------------------------
	// ENDPOINT 2 DESCRIPTOR  (BULK IN)
	//----------------------------------------------------------------------
	0x09,				// bLength: Size of descriptor
	0x05,				// bDescriptorType: Endpoint
	0x82,				// bEndpointAddress: IN, EP2
	0x02,				// bmAttributes: Bulk
	EP2_LEN,0x00,		// wMaxPacketSize: 
	0x01,	            // bInterval: 1ms, ignored for Bulk 
	0x00,0x00
};
const U8 Dev_Descp[] = {
	DEV_LEN,	        // bLength: Size of descriptor
	0x01,				// bDescriptorType: Device	
	0x00,0x01,			// bcdUSB: USB 1.1
	0x00,				// bDeviceClass: none
	0x00,				// bDeviceSubClass: none
	0x00,				// bDeviceProtocol: none
	EP0_LEN,			// bMaxPacketSize0: 16 bytes
	0xDC,0x0A,			// idVendor: 0x0ADC 
	0x21,0x00,  // idProduct: 
	0x01,0x00,			// bcdDevice: device release
	0x00,				// iManufacturer: 
	0x00,				// iProduct: 
	0x00,				// iSerialNumber: none
	0x01				// bnumconfigurations: 1
};


int WaitUSBBulkData(int timeout)
{
	BYTE ep_irq ;
	BYTE usb_irq ;
	int i=0;
	int re=-1;
	while(1)
	{    
		ep_irq  = *(volatile U8*)(__USBEI_REG);
		usb_irq = *(volatile U8*)(__USBUI_REG);


		if(ep_irq & 1)//EP0_IRQ
		{
			ep0_isr();
		}
		if (ep_irq & (1<<1))//EP1_IRQ
		{
			re = 1;
			break;
		}

		if(usb_irq & USB_RESET_IRQ)
		{
			usb_reset();
		}
		else if ( usb_irq & USB_RESUME_IRQ )
		{
			usb_resume();
		}
		else if ( usb_irq & USB_SUSPEND_IRQ )
		{
			usb_suspend();
		}
		if(timeout != -1)
			i++;
		if(i>timeout)
			break;	
		*(volatile U8*)__USBEI_REG = ep_irq;   // Clear Interrupt 
		*(volatile U8*)__USBUI_REG = usb_irq;  // Clear Interrupt

	}
	*(volatile U8*)__USBEI_REG = ep_irq;   // Clear Interrupt 
	*(volatile U8*)__USBUI_REG = usb_irq;  // Clear Interrupt

	return re;
}


#define CMD_GET_INFO 1 //need info
#define CMD_SET_POS 2 //need ack
#define CMD_SET_DATA 3
#define CMD_CLEAR 4

int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("Image view (%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	
	crtc_clock_init();
	SURFACE* frame ;
	frame = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);
	setframebuffer(frame);
	set_draw_target(frame);
	
	draw_rectfill(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(255,255,255));
	lcdon();
	
	usb_clock_init();
	usb_set_description((BYTE*)Cfg_Descp,(BYTE*)Dev_Descp);
	usb_init();
	
	int usbdatalen;
	int curx=0;
	int cury=0;
	U32 usbdatabuf[64/4];
	
	U16* target = (U16*)((U32*)(frame->pixels) + (curx*2) + (cury*frame->pitch));
	
	while(1)
	{
		while(WaitUSBBulkData(-1)==-1);
		usbdatalen = read_usb((U8*)usbdatabuf);
		U32 cmd = usbdatabuf[0];
		switch(cmd)
		{
			case CMD_GET_INFO:
				usbdatabuf[0]=getscreenwidth();
				usbdatabuf[1]=getscreenheight();
				usbdatabuf[2]=16;
				write_usb((U8*)usbdatabuf,12);
				break;
			case CMD_SET_DATA:
				{
					U32 datasize=usbdatabuf[1];
					U32 totalread = 0;
					while(1)
					{
						usbdatalen = read_usb((U8*)target);
						target += usbdatalen/2;
						totalread += usbdatalen;
						if(totalread>=datasize)
							break;
					}
					dcache_invalidate_way();
				}
				break;
			case CMD_SET_POS:
				curx = usbdatabuf[1];
				cury = usbdatabuf[2];
				target = (U16*)((U32)(frame->pixels) + (curx*2) + (cury*frame->pitch));
				break;
			case CMD_CLEAR:				
				draw_rectfill(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(255,255,255));
				break;
		}
	}
	
	while(1);
	return (0);
}
