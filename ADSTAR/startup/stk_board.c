/******************************************************************************
 Copyright (C) 2011      Advanced Digital Chips Inc. 
						http://www.adc.co.kr
 Author : Software Team.

******************************************************************************/

#include "adstar.h"
#include "stk_board.h"

//#define PANASI_D2
//#define PANASI_D3
#define PANASI_D4

void lcdon()
{
#if 0
	*(volatile U32*)0x80022c00 |= 1<<6;    //mc_pwm all counter reset
	*(volatile U32*)0x80022c00 &= ~(1<<6); 

	// pwm period = Clock Select (APB Clock / N) / frequence
    // Ex) System clock 101.25Mhz - > APB clock = 50.625Mhz, PWM frequenct 220Hz, Clock Select APB Clock / 128
    //        pwm period = 50625000(Hz) / 128 / 220(Hz) = 0x705

#ifdef ON_EVM_BOARD
	*(volatile U32*)0x80022c08 = 0x700;    //pwm period 
	*(volatile U32*)0x80022c34 = 0x6ff;    //pwm duty 2	- maximum backlight
	*(volatile U32*)0x80022c10 |= 1<<10;    //pwm independent output 2 ch
	*(volatile U32*)0x80022c00 = 1<<7|0x7;   //pwm enable
#else		// for D2, D3, D4
//   아래 아크로웰 구현 코드 버그임 동작클럭 220Mhz 나옴
//	*(volatile U32*)0x80022c08 = 0x77d;    //pwm period 		// 20200128_AGAPAO for D3, D4 (108Mhz)
//	*(volatile U32*)0x80022c2c = 0x77c;    //pwm duty 2	- maximum backlight		

	*(volatile U32*)0x80022c08 = 0xD00;    //pwm period 	++smlee Set frequence 126.8Mhz
	*(volatile U32*)0x80022c2c = 0xBB3;    //pwm duty      ++smlee duty 90%
	*(volatile U32*)0x80022c10 |= 1<<8;    //pwm independent output 2 ch
	*(volatile U32*)0x80022c00 = 1<<7|0x7;   //pwm enable
DEBUGPRINTF("[END] lcdon() \r\n");		
#endif
#endif

	//backlight on
#ifdef ON_EVM_BOARD
	*R_GP3ODIR = 1<<1;
	*R_GP3OLOW= 1<<1;
	//PCI .. see the LCD Spec
	*R_GP3ODIR = 1<<4;
	*R_GP3OLOW= 1<<4;
	delayms(10);
	*R_GP3OHIGH = 1<<4;
#else	// 20200128_AGAPAO for D2, D3, D4
	
#ifdef PANASI_D2
	*R_GP3ODIR |= (1<<1) | (1<<5);
	*R_GP3OHIGH |= (1<<1) | (1<<5);
#endif
	
#ifdef PANASI_D3
	*R_GP3ODIR |= 1;
	*R_GP3OHIGH |= 1;
#endif
	
#ifdef PANASI_D4
	*R_GP3ODIR |= 1;
	*R_GP3OHIGH |= 1;
#endif
	
#endif
}

void boardinit()
{
#ifdef ON_EVM_BOARD
#ifdef STK_20   // Use STK Board Version 2.0
	*R_PAF0 = (3<<14)|(1<<12)|(1<<10)|(1<<8)|(0xf);//SPI Boot(Internal), P0.7, P0.0, P0.1(mode switch), SND_PWM2R(p,n) 
#else
	*R_PAF0 = (3<<14)|(1<<12)|(1<<10)|(1<<8)|(0xf<<4);//SPI Boot(Internal), P0.7, P0.2, P0.3(mode switch), SND_PWM2L(p,n) 
#endif
	*R_PAF1 = 0; //uart0, nand
	*R_PAF2 = 0; //nand
	*R_PAF3 = (0xf<<12)|(1<<10)|(3<<8)|(1<<7)|(1<<5)|(0xd); //P3.0, P3.1, UART3, P3.4, MPWML2, P3.6, P3.7
	*R_PAF4 = (0xf<<12)|(1<<10)|(1<<8)|(2<<6)|(2<<4)|(2<<2)|(2<<0);//EXIRQ(1,2), UART1, TWI, PIO4.6, PIO4.7
	*R_PAF5 = 0x3f; //P5.(0-2), VSYNC,HSYNC,DISP_EN,CRTC_CLK_OUT
	*R_PAF6 = 0x15; //R+JTAG
	*R_PAF7 = 0x5; //G+JTAG
	*R_PAF8 = 0;  //B
	*R_PAF9 = 0x15;  //serial flash
#endif
	
#ifdef PANASI_D2		// 20200221_AGAPAO - for D2
	*R_PAF0 = (3<<14)|(1<<12)|(1<<10)|(1<<8)|(1<<6)|(1<<4)|(1<<2)|(1<<0);
	*R_PAF1 = (2<<2)|(2<<0);
	*R_PAF2 = 0; //nand
	*R_PAF3 = (3<<14)|(3<<12)|(3<<10)|(3<<8)|(3<<6)|(3<<4)|(3<<2)|(3<<0);	// for D2
	*R_PAF4 = (1<<14)|(1<<12)|(3<<10)|(3<<8)|(2<<6)|(2<<4)|(3<<2)|(2<<0);
	*R_PAF5 = (1<<6)|(1<<4)|(1<<2)|(1<<0);
	*R_PAF6 = 0; 	// R
	*R_PAF7 = 0; 	// G
	*R_PAF8 = 0;	// B
	*R_PAF9 = 0x15;  //serial flash
#endif

#ifdef PANASI_D3		// 20200128_AGAPAO - for D3
	*R_PAF0 = (3<<14)|(1<<12)|(1<<10)|(1<<8)|(1<<6)|(1<<4)|(1<<2)|(1<<0);
	*R_PAF1 = (2<<2)|(2<<0);
	*R_PAF2 = 0; //nand
	*R_PAF3 = (3<<14)|(3<<12)|(3<<10)|(3<<8)|(3<<6)|(3<<4)|(3<<2)|(1<<0);
	*R_PAF4 = (1<<14)|(1<<12)|(3<<10)|(3<<8)|(2<<6)|(2<<4)|(3<<2)|(2<<0);
	*R_PAF5 = (1<<6)|(1<<4)|(1<<2)|(1<<0);
	*R_PAF6 = 0; 	// R
	*R_PAF7 = 0; 	// G
	*R_PAF8 = 0;	// B
	*R_PAF9 = 0x15;  //serial flash
#endif	

#ifdef PANASI_D4		// 20200128_AGAPAO - for D4
	*R_PAF0 = (3<<14)|(1<<12)|(1<<10)|(1<<8)|(1<<6)|(1<<4)|(1<<2)|(1<<0);
	*R_PAF1 = (2<<2)|(2<<0);
	*R_PAF2 = 0; //nand
	//*R_PAF3 = (3<<14)|(3<<12)|(3<<10)|(3<<8)|(3<<6)|(3<<4)|(3<<2)|(1<<0);		// pwm
	*R_PAF3 = (3<<14)|(3<<12)|(3<<10)|(3<<8)|(3<<6)|(3<<4)|(3<<2)|(3<<0);		// backlight gpio
	*R_PAF4 = (1<<14)|(1<<12)|(3<<10)|(3<<8)|(2<<6)|(2<<4)|(3<<2)|(2<<0);
	*R_PAF5 = (1<<6)|(1<<4)|(1<<2)|(1<<0);
	*R_PAF6 = 0; 	// R
	*R_PAF7 = 0; 	// G
	*R_PAF8 = 0;	// B
	*R_PAF9 = 0x15;  //serial flash
	
	// 20200727_AGAPAO reset STM32F415
	*R_GP3ODIR |= (1 << 5);
	//*R_GP3OHIGH |= (1 << 5);
	delayms(100);
	//*R_GP3OLOW |= (1 << 5);
	delayms(100);
	//*R_GP3OHIGH |= (1 << 5);
	*R_GP3ODIR &= ~(1 << 5);
	
	// 20200723_AGAPAO
	//*R_ADCCTRL = F_ADCCTRL_CH0 | F_ADCCTRL_PMS |F_ADCCTRL_APB256 | F_ADCCTRL_EN | F_ADCCTRL_FIFO;		// ADC enable
	*R_ADCCTRL = F_ADCCTRL_CH0 | F_ADCCTRL_PMS |F_ADCCTRL_APB256 | F_ADCCTRL_FIFO;	// ADC disable
	*R_ADCCTRL =0;	// OFF
#endif	
}

