

#include "stdafx.h"
#include "image_transfer.h"
#include "image_transferDlg.h"

#define MAKE_RGB565(r,g,b)	(WORD)((((WORD)r&0xf8)<<8)|(((WORD)g&0xfc)<<3)|(((WORD)b&0xf8)>>3))

void Cimage_transferDlg::download()
{
	CString msg;
	CString filename;
	DWORD dwRead;
	
	
	m_editFile.GetWindowText(filename);
	CFile cfile;
	//check bmp
	BITMAPFILEHEADER bmfHeader;
	BITMAPINFOHEADER bmiHeader;
	if(!cfile.Open(filename,CFile::modeRead) )
	{
		msg.Format(_T("\"%s\":Failed to open\n"),filename);
		AfxMessageBox(msg,MB_ICONERROR);
		return;
	}
	dwRead = cfile.Read(&bmfHeader,sizeof(BITMAPFILEHEADER));

	if(dwRead != sizeof(BITMAPFILEHEADER))
	{
		msg.Format(_T("\"%s\":Failed to read\n"),filename);
		AfxMessageBox(msg,MB_ICONERROR);
		cfile.Close();
		return;
	}
	if(bmfHeader.bfType != 0x4d42)
	{
		msg.Format(_T("\"%s\":Invalid BMP\n"),filename);
		AfxMessageBox(msg,MB_ICONERROR);
		cfile.Close();
		return;
	}
	dwRead = cfile.Read(&bmiHeader,sizeof(BITMAPINFOHEADER));
	if(dwRead != sizeof(BITMAPINFOHEADER))
	{
		msg.Format(_T("\"%s\":Failed to read\n"),filename);
		AfxMessageBox(msg,MB_ICONERROR);
		cfile.Close();
		return;
	}
	if( (bmiHeader.biWidth > 1024) || (bmiHeader.biHeight > 1024) )
	{
		msg.Format(_T("\"%s\":size (>1024) is too big\n"),filename);
		AfxMessageBox(msg,MB_ICONERROR);
		cfile.Close();
		return;
	}
	DWORD datasize = bmfHeader.bfSize - bmfHeader.bfOffBits ;
	DWORD bmplpitch = datasize/bmiHeader.biHeight;
	DWORD pixlen = bmiHeader.biWidth*bmiHeader.biHeight;
	WORD *rgb565buf = new WORD[pixlen];

	int k;
	int m;
	int j;
	//convert RGB565
	if(bmiHeader.biBitCount==24)
	{
		BYTE* databuf = (BYTE*)malloc(datasize);
		cfile.Read(databuf,datasize);
		cfile.Close();
		WORD rgb565;
		m=0;
		for(k = (bmiHeader.biHeight-1) ; k >= 0;k--)
		{

			for(j =0; j < (bmiHeader.biWidth*3) ;)
			{

				rgb565 = MAKE_RGB565(databuf[k*bmplpitch+j+2],databuf[k*bmplpitch+j+1],databuf[k*bmplpitch+j]);
				rgb565buf[m]=rgb565;
				j += 3;
				m++;
			}
		}
		free(databuf);

	}
	else
	{
		AfxMessageBox(_T("Unsupported BMP"),MB_ICONERROR);
		cfile.Close();
		delete [] rgb565buf;
		return ;
	}

	DWORD cmd[64/4];
	int i;
	for(i=0;i<bmiHeader.biHeight;i++)
	{
		cmd[0]=CMD_SET_POS;
		cmd[1]=0;
		cmd[2]=i;
		m_usb.Write(cmd,4+4+4,&dwRead);

		cmd[0]=CMD_SET_DATA;
		cmd[1]=bmiHeader.biWidth*2;
		m_usb.Write(cmd,8,&dwRead);

		m_usb.Write(rgb565buf+(bmiHeader.biWidth*i),bmiHeader.biWidth*2,&dwRead);

	}

	delete [] rgb565buf;
}
