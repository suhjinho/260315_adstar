/*****************************************************************************
*
* Copyright (C) 2014      Advanced Digital Chips, Inc. All Rights Reserved.
*						http://www.adc.co.kr
*
* THIS SOFTWARE IS PROVIDED BY ADCHIPS "AS IS" AND ANY EXPRESS OR IMPLIED
* WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT ARE
* EXPRESSLY AND SPECIFICALLY DISCLAIMED. IN NO EVENT SHALL ADCHIPS BE LIABLE FOR
* ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
* DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
* OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
* HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
* STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
* ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
* POSSIBILITY OF SUCH DAMAGE
*
*****************************************************************************/

#include "adstar.h"

#define FLASH_WRITE_ENABLE	1

#if FLASH_WRITE_ENABLE
#define WRITE_PROTECT_ENABLE do{*(volatile unsigned int*)(0x80000010) = 0x6; *(volatile unsigned int*)(0x8000002c)=0x25C;} while (0)
#define WRITE_PROTECT_DISABLE do{*(volatile unsigned int*)(0x80000010) = 0x6; *(volatile unsigned int*)(0x8000002c)=0x200;} while (0)
#else
#define WRITE_PROTECT_ENABLE 
#define WRITE_PROTECT_DISABLE 
#endif

static int flash_sector_size=4*1024;
static int flash_size=512*1024;
void flash_erase_sector(int sector,int len)
{
	int i;
	WRITE_PROTECT_DISABLE;
	CacheDisable();
	U32 mode = *R_FLMOD;
	*R_FLMOD &= ~(1<<7);//write enable
	U32 addr = sector*flash_sector_size;
	for(i=0;i<len;i++)
	{
		*R_FLSEA=addr;
		addr += flash_sector_size;
	}
	*R_FLMOD = mode;
	CacheEnable();
	WRITE_PROTECT_ENABLE;
}

DSPM void flash_write(U32 addr, BYTE* buf, int len)
{
	int i=0;	
	int buf_count = 0;
	int address = addr;
	
	WRITE_PROTECT_DISABLE;
	CacheDisable();	
	U32 mode = *R_FLMOD;	
	
	if(address & 0xFF)  // 256byte rmiss align
	{				
		int write_len = 256 - (address & 0xff);		
		if(write_len > len)
			write_len = len;
		
		*R_FLCMD = 0x6; // write enable cmd
		*R_FLMOD &= ~(3<<7);//write enable in serial flash control register, cs pin low 
		
		*R_FLCMD = 0x2; // page program cmd
		
		*(volatile U8*)0x80000020 = (address >> 16) & 0xFF;  // address
		*(volatile U8*)0x80000020 = (address >> 8) & 0xFF;
		*(volatile U8*)0x80000020 = address & 0xFF;
		
		for(i=0;i<write_len;i++)
		{
			*(volatile U8*)0x80000020 = buf[buf_count+i];	
		}		
		
		*R_FLMOD = mode;	// write disalbe in serial flash control register, cs pin high			
		while(*R_FLSTS & 1); // check busy
		
		len -= write_len;		
		buf_count+=write_len;
		address += write_len;		
	}
	
	while(len>0)
	{		
		*R_FLCMD = 0x6; // write enable cmd
		*R_FLMOD &= ~(3<<7);//write enable in serial flash control register 
		
		*R_FLCMD = 0x2; // page program cmd
		
		*(volatile U8*)0x80000020 = (address >> 16) & 0xFF;  // address
		*(volatile U8*)0x80000020 = (address >> 8) & 0xFF;
		*(volatile U8*)0x80000020 = address & 0xFF;
		
		if(len>256)
		{
			for(i=0;i<256;i++)
			{
				*(volatile U8*)0x80000020 = buf[buf_count+i];					
			}
		}
		else
		{
			for(i=0;i<len;i++)
			{
				*(volatile U8*)0x80000020 = buf[buf_count+i];					
			}
		}
		
		*R_FLMOD = mode;	   // write disalbe in serial flash control register, cs pin high			
		while(*R_FLSTS & 1); // check busy
		
		len -= 256;		
		buf_count+=256;
		address += 256;		
	}		
	
	CacheEnable();
	WRITE_PROTECT_ENABLE;
}

void flash_read(U32 addr, BYTE* buf, int len)
{
	memcpy((void*)buf,(void*)addr,len);
}

int flash_get_sectorsize()
{
	return flash_sector_size;
}

int flash_get_size()
{
	return flash_size;
}
