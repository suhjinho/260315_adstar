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

#ifndef __adStar_H__
#define __adStar_H__

#define CONFIG_USB_STORAGE
#define CONFIG_USB_OHCI
#define CONFIG_DOS_PARTITION

//#define CLK_SRC     (25000000)
//#define CLK_SRC     (25175000)
//#define CLK_SRC     (28322000)
//#define CLK_SRC     (36861000)
//#define CLK_SRC     (48000000)
//#define CLK_SRC     (51840000)
//#define CLK_SRC     (100000000)
//#define BUS_CLK     (CLK_SRC/2)

typedef signed char __s8;
//typedef unsigned char __u8;

typedef signed short __s16;
//typedef unsigned short __u16;

typedef signed int __s32;
//typedef unsigned int __u32;

typedef signed long long __s64;
//typedef unsigned long long __u64;

//typedef unsigned char boolean;

//typedef signed char s8;
//typedef unsigned char u8;

//typedef signed short s16;
//typedef unsigned short u16;

//typedef signed int s32;
//typedef unsigned int u32;

//typedef signed long long s64;
//typedef unsigned long long u64;

//typedef unsigned char uchar;
//typedef unsigned short ushort;
//typedef unsigned long ulong;

typedef unsigned int	size_t;

/* MACRO for read/write a memory */
#define __raw_readb(a) *((volatile __u8 *)(a))
#define __raw_readw(a) *((volatile __u16 *)(a))
#define __raw_readl(a) *((volatile __u32 *)(a))

#define __raw_writeb(d, a) *((volatile __u8  *)(a))=(__u8)(d)
#define __raw_writew(d, a) *((volatile __u16 *)(a))=(__u16)(d)
#define __raw_writel(d, a) *((volatile __u32 *)(a))=(__u32)(d)

#define adStar_readb(off)		__raw_readb((off))
#define adStar_readw(off)		__raw_readw((off))
#define adStar_readl(off)		__raw_readl((off))

#define adStar_writeb(val, off)	__raw_writeb(val, (off))
#define adStar_writew(val, off)	__raw_writew(val, (off))
#define adStar_writel(val, off)	__raw_writel(val, (off))

#ifndef	 FALSE
#define	 FALSE		0
#endif
#ifndef	 TRUE
#define	 TRUE		1
#endif
#ifndef	 NULL
#define	 NULL		0
#endif

#endif // __adStar_H__

