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

#pragma once

#ifndef _ADSTAR_H_
#define _ADSTAR_H_
#endif

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>

#define ISPM	__attribute__((section(".ispm")))
#define DSPM	__attribute__((section(".dspm")))


#ifdef __GNUG__ // The GNU C++ compiler defines this. Testing it is equivalent to testing (__GNUC__ && __cplusplus). 
extern "C"{
#endif
#include "lib_config.h"
#include "typedef.h"
#include "fatfs/ff.h"	
#include "egl/egl.h"

#include "adstar/util.h"
#include "adstar/cacheutil.h"
#include "adstar/interrupt.h"	
#include "adstar/pmu.h"	
#include "adstar/uart.h"	
#include "adstar/timer.h"	
#include "adstar/nandctrl.h"	
#include "adstar/sdcard.h"	
#include "adstar/gpio.h"	
#include "adstar/dma.h"	
#include "adstar/twi.h"	
#include "adstar/crtc.h"	
#include "adstar/usb.h"	
#include "adstar/soundmixer.h"
#include "adstar/error.h"
#include "adstar/adc.h"
#include "adstar/watchdogtimer.h"
#include "adstar/adStarInit.h"
#include "adstar/serialflash.h"
#include "adstar/spi.h"

#include "usb_host/adstar_usb_host.h"
#include "usb_host/usb_host.h"

/*
for include binary

example)
INCBIN(testbmp, "test.bmp")
SURFACE = loadbmpp(testbmp_data);
int fsize = testbmp_end - testbmp_data;
*/	
	
#define INCBIN_EXTERN(NAME) \
extern const __attribute__((aligned(4))) unsigned char NAME ##_data[];\
extern const unsigned char NAME ##_end[];

#define INCBIN(NAME,FILENAME) \
__asm__(".section .rodata\n" \
		".global _" #NAME "_data\n" \
		".type _" #NAME "_data ,@object \n" \
		".balign 4\n" \
		"_" #NAME "_data:\n" \
		".incbin \"" FILENAME "\"\n" \
		".global _" #NAME "_end\n" \
		".type _" #NAME "_end, @object\n" \
		"_"#NAME"_end:\n" \
		".byte 1\n" \
	);\
	INCBIN_EXTERN(NAME)	
	
#ifdef __GNUG__
}
#endif
