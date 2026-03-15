// usb_bulk_test_win32.cpp : 콘솔 응용 프로그램에 대한 진입점을 정의합니다.
//

#include "stdafx.h"
#include <Windows.h>
#include "AdcBulkUsb.h"

DEFINE_GUID(GUID_ADC_ADSTAR_USB, 
	0xb91d9e33, 0x6927, 0x4b4d, 0xa4, 0xd, 0x48, 0x4c, 0x31, 0x2b, 0x8c, 0x26);

int _tmain(int argc, _TCHAR* argv[])
{
	CAdcBulkUsb usb;
	char wbuffer[512];
	char rbuffer[512];
	if(usb.Open((LPGUID)&GUID_ADC_ADSTAR_USB)==TRUE)
	{
		DWORD nWrite;
		DWORD nRead;
		DWORD len;
		while(1)
		{
			printf(">>");
			gets_s(wbuffer,512);
			if(wbuffer[0] == 'q')
			{
				break;
			}
			len = strlen(wbuffer);
			printf("To USB(%dbyte) >> %s\n",len,wbuffer);
			usb.Write(wbuffer,len,&nWrite);
			if(nWrite!=len)
			{
				printf("Send Error \r\n");
				break;
			}
			usb.Read(rbuffer,512,&nRead);
			rbuffer[nRead]=0;
			printf("From USB(%dbyte) << %s\n",nRead,rbuffer);
		}
		usb.Close();
	}
	return 0;
}

