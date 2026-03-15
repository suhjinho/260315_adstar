#include "adstar.h"
#include "etc_driver/misc.h"
extern void boardinit();
extern void lcdon();

extern unsigned int Anteprima2_png_len;
extern const unsigned char Anteprima2_png[] ;

#define BI_RGB        0L
typedef struct  {
	U32   bfSize;
	U32    bfReserved; 
	U32   bfOffBits; 
	U32  biSize; 
	S32   biWidth; 
	S32   biHeight; 
	U16   biPlanes; 
	U16   biBitCount;
	U32  biCompression; 
	U32  biSizeImage; 
	S32   biXPelsPerMeter; 
	S32   biYPelsPerMeter; 
	U32  biClrUsed; 
	U32  biClrImportant; 
} BITMAPFILEHEADER;

typedef struct  {
	U8    rgbBlue;
	U8    rgbGreen; 
	U8    rgbRed;
	U8    rgbReserved;
} RGBQUAD; 

#define EXTRACT_READ32(startaddr,offset) (U32)(startaddr[offset] + (U32)(startaddr[offset+1]<<8) + (U32)(startaddr[offset+2]<<16) + (U32)(startaddr[offset+3]<<24))

static BITMAPFILEHEADER bmpfh;

SURFACE* LoadSurfaceInfoFromRGB16(U8* bmpdata, U32 w, U32 h, U32 bmpdatasize)
{
	SURFACE *surface = NULL;
	long i, j;

	U32 screenbpp = getscreenbpp();
	if(!(surface = create_surface(w,h,screenbpp ) ) ) 
	{
		return 0;
	}

	debugprintf("w=%d,h=%d,screenbpp=%d\r\n", w, h, screenbpp);
	
	if(screenbpp == 32)//screen: 4byte(1byte reserved) per pixel
	{
		// expand rgb565 data to rgb888
		U32 ibpl;
		U32* rgb32;
		ibpl = ((w*2) + 2) & 0xfffffffc;
		debugprintf("ibpl=%d\r\n", ibpl);
		rgb32 = (U32*)surface->pixels;
		bmpdata += ((h-1)*ibpl);
		for( i=0 ; i<h ; i++ )
		{
			for( j=0 ; j<w ; j++ )
			{
				register U16 bmp = (bmpdata[j*2+1] << 8) | bmpdata[j*2];
//				rgb32[j] = MAKE_RGB888( (((bmp>>8)&0xf8)|4), ((bmp>>3)&0xfc), (((bmp<<3)&0xf8)|4) );	// make RGB666 for D4 LCD
				rgb32[j] = MAKE_RGB888( ((bmp>>8)&0xf8), ((bmp>>3)&0xfc), ((bmp<<3)&0xf8) );	// make RGB565 for D4 LCD
			}
			bmpdata -= ibpl; //2byte align
			rgb32 += (surface->pitch/4);
		}
		surface->pixtype = PIX_FMT_RGB888;
	}
	else // remap rgb565 data to rgb565
	{
		U32 ibpl;
		U16* rgb565data;
		ibpl = ((w*2) + 2) & 0xfffffffc;
		debugprintf("ibpl=%d\r\n", ibpl);
		rgb565data = (U16*)surface->pixels;
		bmpdata += ((h-1)*ibpl);
		for( i=0 ; i<h ; i++ )
		{
			for( j=0 ; j<w ; j++ )
			{
				rgb565data[j] = (bmpdata[j*2+1] << 8) | bmpdata[j*2];
			}
			bmpdata -= ibpl; //2byte align
			rgb565data += (surface->pitch/2);
		}
		surface->pixtype = PIX_FMT_RGB565;
	}

	return surface;

}

SURFACE* loadbmp16(char* fname)
{
	U32 nRead;
	FIL fp;
	SURFACE* surface;
	U8* bmpdata;
	U32 datasize;
	U16 ID;
	
	/* load windows BMP file */
	FRESULT res = f_open(&fp,fname,FA_READ|FA_OPEN_EXISTING);
	if( res != FR_OK )
	{
		debugprintf("Cannot open : %s\r\n", fname);
		return 0;
	}
	f_read(&fp,&ID,2,&nRead);
	f_read(&fp,(void *)(&bmpfh),sizeof(BITMAPFILEHEADER),&nRead);
	if(ID != 0x4d42) // "BM"
	{
		debugstring("Invalid BMP-ID\r\n");
		f_close(&fp);
		return 0;
	}

	f_lseek(&fp,bmpfh.bfOffBits);
	datasize = bmpfh.bfSize - bmpfh.bfOffBits;
	bmpdata =(U8*) malloc(datasize);
	f_read(&fp,bmpdata,datasize,&nRead);
	f_close(&fp);	
	 
	debugprintf("datasize=%d\r\n", datasize);
	
	surface = LoadSurfaceInfoFromRGB16(bmpdata, bmpfh.biWidth, bmpfh.biHeight, datasize);
	free(bmpdata);
	return surface;
}

int main()
{

	boardinit();
	
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR Image View.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");

	nand_set_cfg(0x1111);
	FATFS fs;
	f_mount(DRIVE_NAND,&fs);

	crtc_clock_init();
	lcdon();
	*(volatile U32*)0x80022c08 = 0x700;
	*(volatile U32*)0x80022c34 = 0x6ff;
	*(volatile U32*)0x80022428 = 0xffffffff;
		
	SURFACE* frame = createframe(800,480,16);
	SURFACE* frame2 = createframe(800,480,16);
	setscreen(SCREEN_800x480,SCREENMODE_RGB565);
//	setscreenex(800,480,scmode,824,(8<<16)|14,(24<<16)|824 ,493 ,(5<<16)|2 ,(13<<16)|493 );
//	setscreenex(800,480,SCREENMODE_RGB888,864,(8<<16)|14,(54<<16)|864 ,512 ,(5<<16)|2 ,(30<<16)|512 );		// AGAPAO - D3R
	//*(volatile U32*)0x80022424 |= 0x01;	// test pattern

	setdoubleframebuffer(frame, frame2);	
	set_draw_target(frame);
	set_draw_target(getbackframe());
	draw_rectfill_h_gradient(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(0x0,0x0,0x0), MAKE_COLORREF(0xff,0xff,0xff));
	flip();
	delayms(5000);
	
	//draw_rectfill(0,0,getscreenwidth(),getscreenheight(),MAKE_COLORREF(0,0,0));
	int i=0;
	U8 fname[30];
	SURFACE* surf;
	
	set_draw_target(getbackframe());
	sprintf(fname, "test/0-565.bmp");
	StartEstimate();
	surf = loadbmp(fname);
	debugprintf("bpp=%d\r\n", surf->bpp);
	draw_surface(surf,0,0);
	EndEstimate("Time : ");
	flip();
	release_surface(surf);
	delayms(5000);

#if 1
	for(i = 0; i < 16; i++)
	{
		set_draw_target(getbackframe());
		sprintf(fname, "test/%d.bmp", i);
		surf = loadbmp(fname);
		draw_surface(surf,0,0);
		flip();
		release_surface(surf);
		delayms(5000);
	}
#endif
	// SURFACE* surf2 = loadpngp((U8*)Anteprima2_png,Anteprima2_png_len);
	// draw_surface(surf2,100,100);

	// release_surface(surf2);
	
	while(1);
	
	return (0);
}
