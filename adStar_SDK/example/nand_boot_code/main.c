#include "adstar.h"
/*
	Don't Use global variable
	*/

#define NAND_BLOCK_SIZE (2048*64)
#define NAND_PAGE_SIZE	2048
#define NAND_PAGE_PER_BLOCK	64

#define NAND_ROW_ADDR_LEN 19
//#define NAND_ROW_ADDR_LEN 16
#define NAND_ECC_BIT 4
#define PARITY_OFFSET_4 20
#define PARITY_OFFSET_24 84	
	
static U32 myget_pll(int num)
{
	int m,n,o;
	int is,os;
	int pllcon;
	pllcon = *R_PLLCON;
	switch(num)
	{
	case 0:
		os = (pllcon>>4) & 0x7;
		is = pllcon & 0x7;
		break;
	case 1:
		os = (pllcon>>12) & 0x7;
		is = (pllcon>>8) & 0x7;

		break;
	default:
		return 0;
	}

	switch(is)
	{
	case 0:
		n=1;		break;
	case 1:
		n=2;		break;
	case 2:
		n=4;		break;
	case 3:
		n=6;		break;
	case 4:
		n=8;		break;
	case 5:
		n=10;		break;
	case 6:
		n=12;		break;
	case 7:
		n=16;		break;
	default:		return 0;
	}
	switch(os)
	{
	case 0:
		m=180;o=1;		break;
	case 1:
		m=120;o=1;		break;
	case 2:
		m=81;o=1;		break;
	case 3:
		m=48;o=1;		break;
	case 4:
		m=180;o=2;		break;
	case 5:
		m=81;o=3;		break;
	case 6:
		m=48;o=2;		break;
	case 7:
		m=48;o=4;		break;
	default:		return 0;
	}
	return  OSC_CLOCK*m/(n*o);
}

static U32 myget_ahb_clock()
{
	U8 pres;
	U32 ahbclock;
	U32 mainclock;//after prescaler
	if ((*R_CLKCON) & 0x1)//PLL?
	{
		mainclock = myget_pll(0);
	}
	else
	{
		return OSC_CLOCK;
	}

	//compute prescaler
	pres = (*R_CLKCON)>>16;
	pres &=0xf;
	ahbclock = mainclock/(pres+1);
	return (U32)ahbclock;
}

U32 myget_apb_clock()
{
	U32 ahbclock = myget_ahb_clock();
	return ahbclock/2;
}

static void SDramInit()
{
	register int addr;
	addr = 0x80000400 ;
	register int ahbclock;
	*(volatile unsigned int*)addr = 0x10059;   //16MBytes, CAS Lantency 2  modify lab
	ahbclock = myget_ahb_clock();
	//*(volatile unsigned int*)(addr+4) = 0xc2f; //FEEDBACK Clock control	// 48MHz 
	*(volatile unsigned int*)(addr+4) = 0xc64; //FEEDBACK Clock control	// 101MHz 
}
void mydelay()
{
	int i;
	for(i=0;i<100;i++)
	{
		asm("nop");
	}
}

static void PMUInit()
{
	PMU_WRITE_ENABLE;
	*(volatile unsigned int*)R_BODCON= 0x0;       //  BOD disable        
	*(volatile unsigned int*)R_PLLCON= 0x003524; // PLL1 48M, PLL0 101M
	register int i asm( "%r10" ) = 10000;
	while ( i-- )
	{
		asm( "nop" );
	}
	*(volatile unsigned int*)R_CLKCON = F_CLKCON_CRTC_DSC2|F_CLKCON_CRTC_PLL1|F_CLKCON_SCLK_PLL0;//CRTC=CRTDOT/2, CRTDOT=PLL1, SYSTEM-CLOCK=PLL0
	PMU_WRITE_DISABLE;
}

void boardinit()
{
	*R_PAF0 = 0xD500;
	*R_PAF1 = 0; //uart, nand
	*R_PAF2 = 0; //nand
	//*R_PAF3 = 0x0; //sram:address,data
}

#define UART_BAUD 115200


void myUartPutCh(char ch)
{
	U32 uart_base = (U32)R_UART_BASE(0);
	
	//wait empty
	while(!((*(volatile U32*)(uart_base + UART_LSR))  & F_ULS_TEMP));
	*(volatile u8*)(uart_base+UART_THR) = ch;
	
}

void mydebugstring(const char* str)
{
	while(*str)
	{
		myUartPutCh(*str);
		str++;
	}
}

void myuart_init()
{
	U32 apbclock;
	U32 stopbit = 1;
	U32 databits = 8;
	U32 uart_base = (U32)R_UART_BASE(0);
	apbclock = myget_apb_clock();
	
	U16 divisor = apbclock/(UART_BAUD*16) ;

	if( (apbclock%(UART_BAUD*16)) > ((UART_BAUD*16)/2))
		divisor++;

	U32 lcr;//line control register
	lcr = ((stopbit - 1) << 2) + (databits - 5);
	
	*(volatile U32*)(uart_base + UART_FCR) = F_UFC_FIFOEN|F_UFC_RFTL_1;
	lcr |= F_ULC_DLAB;
	*(volatile U32*)(uart_base + UART_LCR) = lcr;
	*(volatile U32*)(uart_base + UART_DIV_LO) = divisor&0xff;
	*(volatile U32*)(uart_base + UART_DIV_HI) = (divisor>>8)&0xff;
	lcr &= ~F_ULC_DLAB; //divisor latch access disable, fifo control write mode.
	*(volatile U32*)(uart_base + UART_LCR) = lcr;
	*(volatile U32*)(uart_base + UART_IER) = 0;//disable rx/tx interrupts
}

extern void Reset_Start();
typedef void (*fp)(void) ;
fp vector_table[] __attribute__((section (".vects")))=
{
	Reset_Start                , /* V00 : Reset Vector          */
};

static void WaitBusy()
{
	// Check Busy End
	while ( !(*(volatile U8*)R_NFMSTAT & 0x01) );
	while ( !(*(volatile U8*)R_NFMSTAT & 0x02) ); // for "trr" timing,see Nand-Flash data sheet
	int i;
	for( i=0;i<1;i++);
}

__inline__ void nand_reset()
{
	*(volatile char *)R_NFMCMD  = NAND_COMM_RESET ;  // Read 
	WaitBusy();
}

U16 nand_id_read(void)
{
	U32 id = *R_NFMID;
	return (U16)id;
}

static void setpageaddress( U32 pagenum, U32 offset )
{
	int i;
	int k;
	U8 mask;
	U8 validbit;
	*( volatile U8 * )R_NFMADDR  = offset & 0xff ; // A0-A7
	if( NAND_PAGE_SIZE != 512 )
		*( volatile U8 * )R_NFMADDR  = offset >> 8 ;

	for( i = 0; i < NAND_ROW_ADDR_LEN; i += 8 )
	{
		mask = 0;
		validbit = ( NAND_ROW_ADDR_LEN - i ) > 8 ? 8 : ( NAND_ROW_ADDR_LEN - i );
		for( k = 0; k < validbit; k++ )
			mask |= ( 1 << k );
		*( volatile U8 * )R_NFMADDR  = ( U8 )( pagenum  & mask ) ; // Row Address
		pagenum = pagenum >> 8;
	}
}
static void setspareaddr( U32 pagenum )
{
	if( NAND_PAGE_SIZE == 512 )
		setpageaddress( pagenum, 0 );
	else
	{
		int i;
		int k;
		U8 mask;
		U8 validbit;
		*( volatile U8 * )R_NFMADDR  = 0 ;
		if( NAND_PAGE_SIZE != 512 )
			*( volatile U8 * )R_NFMADDR  =  NAND_PAGE_SIZE >> 8;

		for( i = 0; i < NAND_ROW_ADDR_LEN; i += 8 )
		{
			mask = 0;
			validbit = ( NAND_ROW_ADDR_LEN - i ) > 8 ? 8 : ( NAND_ROW_ADDR_LEN - i );
			for( k = 0; k < validbit; k++ )
				mask |= ( 1 << k );
			*( volatile U8 * )R_NFMADDR  = ( U8 )( pagenum  & mask ) ; // Row Address
			pagenum = pagenum >> 8;
		}
	}
}

static BOOL mynand_phy_readspare( U32 pageaddr, void *buffer )
{
    int i;
    char* buf;
    volatile U8 g_dummy = *R_NFMSTAT; //clear busy
    buf = ( U8* )buffer;
#if (NAND_PAGE_SIZE == 512)
    {
        *( volatile U8 * )R_NFMCMD  = NAND_CMD_READSPARE ; // Read
        setspareaddr( pageaddr );
    }
#else
    {
        *( volatile U8 * )R_NFMCMD  = NAND_CMD_READ0 ;
        setspareaddr( pageaddr );
        *( volatile U8 * )R_NFMCMD  = NAND_CMD_READSTART ;
    }
#endif
    // Check Busy End
    WaitBusy();
    for( i = 0; i < 16; i++ )
        buf[i] = *( volatile U8* )R_NFMDATA;
    // Check Busy End
    while ( !( *( volatile U8* )R_NFMSTAT & 0x02 ) ); // for "trr" timing,see Nand-Flash data sheet
    return TRUE;
}

U8 mynand_phy_readpage(U32 pageaddr, U8 *buffer)
{
    U8* buf = ( U8* )buffer;
    volatile U32 g_dummy;
#if	(NAND_ECC_BIT==24)
    {
        int j;
        for( j = 0; j < NAND_PAGE_SIZE / 1024; j++, buf += 1024 )
        {
            g_dummy = *R_NFMSTAT; //clear busy
            *( volatile char * )R_NFMCMD  = NAND_CMD_READ0 ; // Read
            setpageaddress( pageaddr, j * 1024 );
            *( volatile char * )R_NFMCMD  = NAND_CMD_READSTART ; // Read
            g_dummy = *R_NFMMLCECC( 10 );
            WaitBusy();
            //set  ecc location
            *R_NFMSPADDR = NAND_PAGE_SIZE + ( j * 4 * 11 ) + PARITY_OFFSET_24;
            *R_NFMCON |= ( 1 << 16 );
            while( 1 )
            {
                U32 stat = *R_NFMSTAT;
                if( stat & ( 1 << 2 ) ) //wait for auto decoding
                {
                    if ( ( stat & ( 1 << 3 ) ) == 0 )
                    {
                        if( stat < ( 1 << 11 ) )
                            mydebugstring( "ECC Decoding error\r\n" );
                    }
                    break;
                }
            }
            U32 i;
            if( ( U32 )( &buf[0] ) & 1 ) //1byte boundry
            {
                for( i = 0; i < 1024; )
                {
                    buf[i] = *( volatile U8* )R_NFMECD;
                    buf[i + 1] = *( volatile U8* )R_NFMECD;
                    buf[i + 2] = *( volatile U8* )R_NFMECD;
                    buf[i + 3] = *( volatile U8* )R_NFMECD;
                    i += 4;
                }
            }
            else if( ( U32 )( &buf[0] ) & 2 ) //2byte boundry
            {
                for( i = 0; i < 1024; )
                {
                    *( U16* )( buf + i ) = *( volatile U16* )R_NFMECD;
                    *( U16* )( buf + i + 2 ) = *( volatile U16* )R_NFMECD;
                    *( U16* )( buf + i + 4 ) = *( volatile U16* )R_NFMECD;
                    *( U16* )( buf + i + 6 ) = *( volatile U16* )R_NFMECD;
                    i += 8;
                }
            }
            else
            {
                for( i = 0; i < 1024; )
                {
                    *( U32* )( buf + i ) = *R_NFMECD;
                    *( U32* )( buf + i + 4 ) = *R_NFMECD;
                    *( U32* )( buf + i + 8 ) = *R_NFMECD;
                    *( U32* )( buf + i + 12 ) = *R_NFMECD;
                    i += 16;
                }
            }
            while ( !( *( volatile U8* )R_NFMSTAT & 0x02 ) ); // for "trr" timing,see Nand-Flash data sheet
        }
        return TRUE;
    }
#elif (NAND_ECC_BIT==4)
    {
        int j;
        for( j = 0; j < NAND_PAGE_SIZE / 512; j++, buf += 512 )
        {
            g_dummy = *R_NFMSTAT; //clear busy
            *( volatile char * )R_NFMCMD  = NAND_CMD_READ0 ; // Read
            setpageaddress( pageaddr, j * 512 );
            *( volatile char * )R_NFMCMD  = NAND_CMD_READSTART ; // Read
            //set  ecc location
            *R_NFMSPADDR = NAND_PAGE_SIZE + ( j * 4 * 2 ) + PARITY_OFFSET_4;
            g_dummy = *R_NFMMLCECC( 10 ); //clear
            WaitBusy();
            *R_NFMCON |= ( ( 1 << 16 ) | ( 1 << 15 ) ); //4bit, AUTO ECC
            while( 1 )
            {
                U32 stat = *R_NFMSTAT;
                if( stat & ( 1 << 2 ) ) //wait for auto decoding
                {
                    if ( ( stat & ( 1 << 3 ) ) == 0 )
                    {
                        if( stat < ( 1 << 11 ) )
                            mydebugstring( "ECC Decoding error\r\n");
                    }
#ifdef NAND_DEBUG
                    if( ( stat >> 12 ) & 0x1f )
                    {
                        mydebugstring("error bit count\n");
                    }
#endif
                    break;
                }
            }
            U32 i;
            if( ( U32 )( &buf[0] ) & 1 ) //1byte boundry
            {
                for( i = 0; i < 512; )
                {
                    buf[i] = *( volatile U8* )R_NFMECD;
                    buf[i + 1] = *( volatile U8* )R_NFMECD;
                    buf[i + 2] = *( volatile U8* )R_NFMECD;
                    buf[i + 3] = *( volatile U8* )R_NFMECD;
                    i += 4;
                }
            }
            else if( ( U32 )( &buf[0] ) & 2 ) //2byte boundry
            {
                for( i = 0; i < 512; )
                {
                    *( U16* )( buf + i ) = *( volatile U16* )R_NFMECD;
                    *( U16* )( buf + i + 2 ) = *( volatile U16* )R_NFMECD;
                    *( U16* )( buf + i + 4 ) = *( volatile U16* )R_NFMECD;
                    *( U16* )( buf + i + 6 ) = *( volatile U16* )R_NFMECD;
                    i += 8;
                }
            }
            else
            {
                for( i = 0; i < 512; )
                {
                    *( U32* )( buf + i ) = *R_NFMECD;
                    *( U32* )( buf + i + 4 ) = *R_NFMECD;
                    *( U32* )( buf + i + 8 ) = *R_NFMECD;
                    *( U32* )( buf + i + 12 ) = *R_NFMECD;
                    i += 16;
                }
            }
            while ( !( *( volatile U8* )R_NFMSTAT & 0x02 ) ); // for "trr" timing,see Nand-Flash data sheet
        }
        return TRUE;
    }
#else
    {
        g_dummy = *R_NFMSTAT; //clear busy
        *( volatile char * )R_NFMCMD  = NAND_CMD_READ0 ; // Read
        setpageaddress( pageaddr, 0);
        if( NAND_PAGE_SIZE != 512 )
            *( volatile char * )R_NFMCMD  = NAND_CMD_READSTART ; // Read
        // Check Busy End
        WaitBusy();
        U32 i;
        for( i = 0; i < NAND_PAGE_SIZE; )
        {
            *( U32* )( buf + i ) = *R_NFMDATA;
            *( U32* )( buf + i + 4 ) = *R_NFMDATA;
            *( U32* )( buf + i + 8 ) = *R_NFMDATA;
            *( U32* )( buf + i + 12 ) = *R_NFMDATA;
            i += 16;
        }
        while ( !( *( volatile U8* )R_NFMSTAT & 0x02 ) ); // for "trr" timing,see Nand-Flash data sheet
        return TRUE;
    }
#endif
}

void copydata_from_nand(U8* dest, int startblock, int blockcnt)
{
    int j, k;
    int badcnt;
    U8	spare[16];
    for( badcnt = 0, k = startblock; k < ( startblock + blockcnt ); k++ )
    {
        int pagenum ;
        //mydebugstring("block read");
        while( 1 )
        {
            pagenum = ( badcnt + k ) * NAND_PAGE_PER_BLOCK;
            mynand_phy_readspare( pagenum, spare ); //check bad block
            if ( spare[0] == 0xFF )
                break;
            mydebugstring( "bad block\r\n" );
            badcnt++;
        }
        for( j = 0 ; j < NAND_PAGE_PER_BLOCK; j++ )
        {
            mynand_phy_readpage( pagenum + j, dest );
            dest += NAND_PAGE_SIZE;
            //mydebugstring( "." );
        }
        //mydebugstring("\r\n");
    }
}

void adStarInit()
{
	PMUInit();
	SDramInit();
}

//// Run application 
//#define BOOTLOADER_STARTADDR 0x20000000

//// USE Bootloader_Ram
#define BOOTLOADER_STARTADDR 0x20800000

#define COPY_BLOCK 7//128K*7Mbyte
int main()
{
	void (*startfp)();
	boardinit();
	myuart_init();
	*R_NFMCFG  = 0x4444;
	nand_reset();
	mydebugstring("Nand Booting.\r\n");
	//U16 id = nand_id_read();
	copydata_from_nand((U8*)BOOTLOADER_STARTADDR,1,COPY_BLOCK); 
	startfp = (void (*)())(*(volatile unsigned int*)BOOTLOADER_STARTADDR);
	startfp();
	while(1);
	return 0;
}
