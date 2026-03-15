

#include "adstar.h"

void boardinit();
#define USE_DMA
//#define INT_MODE //interrupt mode
#define FILE_SAVE //save data at file-system

#if defined(USE_DMA) && defined(INT_MODE)
#error configuration error
#endif

//#define SAMPLE_COUNT (16479*5) // 5sec , 16479 = (101250000/2)/256/12
#define SAMPLE_RATE	(101250000/2/256/13)//SAMPLE per SEC
#define SAMPLE_COUNT (SAMPLE_RATE*5) // 5sec 

int samplecnt=0;
U16* samples ;
volatile bool bRec=false;

#ifdef INT_MODE
void adc_isr()
{
	while(1)
	{
		U32 status = *R_ADCSTAT;
		if((status & (1<<4))==0)//fifo not empty
		{
			U16 ADC_Result;
			ADC_Result = *R_ADCFIFO ^ 0x200;   // unsigned -> signed data
			ADC_Result &= 0x3ff;
			samples[samplecnt]=ADC_Result<<6;
			samplecnt++;
			if(samplecnt>=SAMPLE_COUNT)
			{
				*R_ADCCTRL = 0;
				bRec = false;
				break;
			}
		}
		else
			break;
	}
}
#endif

#ifdef FILE_SAVE

struct wavhdr_t {
	//RIFF header
	U32 ID; // 0x46464952 "RIFF"
	U32 chunksize;
	U32 format;//0x45564157 "WAVE"

	U32 fmtID; // 0x20746d66 "fmt "
	U32 subchunk1size; 

	U16 wFormatTag; // PCM = 1 (i.e. Linear quantization)	Values other than 1 indicate some form of compression.
	U16 nChannels; // mono = 1, stereo = 2
	U32 nSamplesPerSec; // frequency
	U32 nAvgBytesPerSec;
	U16 nBlockAlign;
	U16 wBitsPerSample;
	U32 datamagic;//"DATA
	U32 datalen;
};
#endif  //FILE_SAVE

void adc_with_dma()
{
	debugstring("ADC Record (DMA Mode)\r\n");
	int dmach = get_free_dma();
	*R_ADCCTRL = F_ADCCTRL_CH3 | F_ADCCTRL_PMS |F_ADCCTRL_APB256 | F_ADCCTRL_EN | F_ADCCTRL_FIFO |F_ADCCTRL_DME;
	dcache_invalidate_way();
	U32 conval = DMA_CON_DST_16BIT|DMA_CON_SRC_16BIT|DMA_CON_DST_INCR;
	*R_DMASRC(dmach)=(U32)R_ADCFIFO;
	*R_DMADST(dmach)=(U32)samples;
	if(SAMPLE_COUNT<0xfff)
	{
		conval |= SAMPLE_COUNT;//16bit transfer
	}
	else
	{
		U32 transfersize=32;
		U32 reloadcnt  = (SAMPLE_COUNT/transfersize)-1;
		conval |= transfersize;
		*R_DMASGA(dmach)=0;
		*R_DMADSA(dmach)=0;
		*R_DMAARCNT(dmach) = reloadcnt;
	}

	*R_DMACON(dmach)=conval;
	*R_DMACFG(dmach)= (1<<13)|(0xa<<4)|1;
	while((*R_DMACFG(dmach))&1);
	set_free_dma(dmach);
	samplecnt = SAMPLE_COUNT;
	// for voice
	int i;
	for(i=0;i<SAMPLE_COUNT;i++)
	{
		samples[i] ^= 0x200;   // unsigned -> signed data
		samples[i] = (samples[i]&0x3ff)<<6;
	}
}

int main()
{
	boardinit();
	uart_config(0,115200,DATABITS_8,STOPBITS_1,UART_PARNONE);
	debugstring("================================================\r\n");
	debugprintf("ADSTAR Voice(ADC) Rec Program.System Clock(%dMhz)\r\n",get_ahb_clock()/1000000);
	debugstring("================================================\r\n");
	sound_init();


	samplecnt=0;
	samples = (U16*)malloc(SAMPLE_COUNT * 2);

#ifdef INT_MODE
	debugstring("ADC Interrupt Mode \r\n");
	set_interrupt(INTNUM_ADC,adc_isr);
	enable_interrupt(INTNUM_ADC,TRUE);
	debugstring("Record ....\r\n");
	bRec = TRUE;
	*R_ADCCTRL = F_ADCCTRL_CH3 | F_ADCCTRL_PMS |F_ADCCTRL_APB256 | F_ADCCTRL_EN | F_ADCCTRL_FIFO;
	while(bRec);
	*R_ADCCTRL =0;
#else
#ifdef USE_DMA
	adc_with_dma();
#else
	debugstring("ADC Polling Mode \r\n");
	debugstring("Record ....\r\n");
	*R_ADCCTRL = F_ADCCTRL_CH3 | F_ADCCTRL_PMS |F_ADCCTRL_APB256 | F_ADCCTRL_EN | F_ADCCTRL_FIFO;
	while(1)
	{
		U32 status = *R_ADCSTAT;
		if((status & (1<<4))==0)//fifo not empty
		{
			U16 ADC_Result;
			ADC_Result = *R_ADCFIFO ^ 0x200;  // unsigned -> signed data
			ADC_Result &= 0x3ff;
			samples[samplecnt]=ADC_Result<<6;
			samplecnt++;
			if(samplecnt>=SAMPLE_COUNT)
				break;
		}
	}
	*R_ADCCTRL = 0;//off
#endif//polling
#endif//INTMODE

#ifdef FILE_SAVE
	U8 ALIGN4 wavehead[]={
		0x52,0x49,0x46,0x46,0xe2,0x9b,0x01,0x00,0x57,0x41,0x56,0x45,0x66,0x6d,0x74,0x20,
		0x10,0x00,0x00,0x00,0x01,0x00,0x01,0x00,0x80,0x3e,0x00,0x00,0x00,0x7d,0x00,0x00,
		0x02,0x00,0x10,0x00,0x64,0x61,0x74,0x61,0x00,0x00,0x00,0x00};
	FATFS fs;
	FIL f;
	U32 nWrite;
	struct wavhdr_t *wh = (struct wavhdr_t* )wavehead;

	f_mount(DRIVE_NAND,&fs);
	f_open(&f,"rec.wav",FA_OPEN_ALWAYS|FA_WRITE);
	/*
	file size = 4+ RIFF-Chunksize
	RIFF-Chunksize= 40 + pcm data size
	file size = 4+ 40 + pcm data size
	*/
	wh->wBitsPerSample=16;
	wh->nSamplesPerSec=SAMPLE_RATE;//16Khz
	wh->chunksize = 44-8+samplecnt*2;//16bit
	wh->datalen = samplecnt*2;
	f_write(&f,(void*)wh,44,&nWrite);
	f_write(&f,samples,samplecnt*2,&nWrite);
	f_close(&f);
	debugstring("rec.wav was created \r\n");
	WAVE* pwave = sound_loadwav("rec.wav");
	
	if(pwave)
	{
		debugstring("play..\r\n");
		sound_play(pwave);
		while(sound_isplay(pwave));
		sound_release(pwave);
	}

#else // not FILE_SAVE
	debugprintf("%d byte recorded\r\n",samplecnt*2);
	WAVE *pWav = sound_loadrawp(samples,SAMPLE_RATE,PCMTYPE_UM16,samplecnt*2);
	if(pWav)
	{
		debugstring("play....\r\n");
		sound_play(pWav);
		while(sound_isplay(pWav));
		free(pWav);//samples was allocated by user, don't use sound_release
	}
#endif //FILE_SAVE
	debugstring("Play Done\r\n");
	free(samples);
	while(1);
}
