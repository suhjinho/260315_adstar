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
#include "at24cxx_eeprom.h"

/*
 * addr : Word Address
 * buffer : Writing Buffer
 * length : Size of Writing
 */
/***** 20200206_AGAPAO - modify for 24LC16 *****/
int at24cxx_eeprom_write (U16 addr, U8 *buffer, int length)
{  
	U32 startaddr = addr;
	U32 endaddr = addr+length-1;
	U32 startpage;
	U32 endpage;
	U32 offset;
	U32 i;
	int wcnt=0,len, ret;
    U8 waddr[2];
	
	if ((length <= 0) || (addr > AT24CXX_EEPROM_MAXADDR)) {
        debugstring("Invalid Address\n\r");
        return -1;
    }
	
	startpage = startaddr/AT24CXX_EEPROM_PAGESIZE;
	endpage = endaddr/AT24CXX_EEPROM_PAGESIZE;
	
	for(i=startpage;i<endpage+1;i++)
	{
		offset = addr%AT24CXX_EEPROM_PAGESIZE;
		
		if(offset + length > AT24CXX_EEPROM_PAGESIZE)
		{
			len = AT24CXX_EEPROM_PAGESIZE - offset;
		}
		else
		{
			len = length;
		}

		waddr[0] = addr >> 8;
		waddr[1] = addr & 0xff;
		
		ret = twi_write (AT24CXX_EEPROM_ADDR | (waddr[0] << 1), &waddr[1], 1, buffer, len);
		if (ret < 0) {
			PRINTLINE;		
			
			break;
		}
		
		/*  Write Cycle Time of AT24CXX EEPROM: 5ms */
		delayms(5);
		
		buffer += len;
		addr += len;
		wcnt += len;
		length -= len;
	} 
    return wcnt;
}

/*
 * addr : Word Address
 * buffer : Reading Buffer
 * length : Size of Reading
 */
/***** 20200206_AGAPAO - modify for 24LC16 *****/
int at24cxx_eeprom_read (u16 addr, u8 *buffer, int length)
{
	U32 startaddr = addr;
	U32 endaddr = addr+length-1;
	U32 startpage;
	U32 endpage;
	U32 offset;
	U32 i;
	int rcnt=0,len, ret;
    U8 waddr[2];
	
	if ((length <= 0) || (addr > AT24CXX_EEPROM_MAXADDR)) {
        debugstring("Invalid Address\n\r");
        return -1;
    }
	
	startpage = startaddr/AT24CXX_EEPROM_PAGESIZE;
	endpage = endaddr/AT24CXX_EEPROM_PAGESIZE;
	
	for(i=startpage;i<endpage+1;i++)
	{
		offset = addr%AT24CXX_EEPROM_PAGESIZE;
		
		if(offset + length > AT24CXX_EEPROM_PAGESIZE)
		{
			len = AT24CXX_EEPROM_PAGESIZE - offset;
		}
		else
		{
			len = length;
		}
		waddr[0] = addr >> 8;
		waddr[1] = addr & 0xff;
		
		ret = twi_read (AT24CXX_EEPROM_ADDR | (waddr[0] << 1), &waddr[1], 1, buffer, len);
		if (ret < 0) {
			PRINTLINE;		
			
			break;
		}
		
		/*  Write Cycle Time of AT24CXX EEPROM: 5ms */
		delayms(5);
		
		buffer += len;
		addr += len;
		rcnt += len;
		length -= len;
	} 
    return rcnt;
}
