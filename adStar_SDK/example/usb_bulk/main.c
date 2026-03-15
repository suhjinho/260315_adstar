
#include "adStar.h"
extern void boardinit();


const U8 Cfg_Descp[] = {
    0x09,		        // bLength: Size of descriptor
    0x02,				// bDescriptorType: Configuration	
    0x24,0x00,		// wTotalLength: Cfg+Ifc+Class+Ep = 46 bytes
    0x01,				// bNumInterfaces: 1 interface
    0x01,				// bConfigurationValue: 1
    0x00,				// iConfiguration: none
    0x40,				// bmAttributes: Self powered 
    0xFA,				// MaxPower: 500mA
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
    0x00,0x00,			// ܧࠫ ߈ ևՂ dummy Lՙ. WriteEP0֮ߡܭ óخ ȏҢ ݱյ؏ յڌئ ֎ߺՙ. 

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
    0x10,0x01,			// bcdUSB: USB 1.1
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

int main()
{
	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("START\r\n");
	debugstring("================================================\r\n");
	debugprintf("ADSTAR USB Bulk Transfer.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	usb_clock_init();
	
	usb_set_description((BYTE*)Cfg_Descp,(BYTE*)Dev_Descp);
    usb_init();
	
	
	int ret;
	char buf[512];
	while(1)
	{
		debugstring("Waiting for data....\r\n");
		while(WaitUSBBulkData(-1)==-1);
		ret = read_usb(buf);
		debugprintf("%d byte received\r\n",ret);
		write_usb(buf,ret);		
		//for debug
		buf[ret]=0;
		debugstring(buf);
		debugstring("\r\n");
	}

	return 0;
}
