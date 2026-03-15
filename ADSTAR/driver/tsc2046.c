#include "adStar.h"
#include "tsc2046.h"
#include "at24cxx_eeprom.h"
#include "../afl_font.h"

#define ADDR_VCAL	250	// refer to profile.c make sure without collision
#define CAL_NUM 	5
#define CAL_MAGIC	0x15a6bc3f

static bool get_touchxy_cur(int* x, int* y);
extern void lcdon();

typedef struct
{
	int x;
	int y;
} _cal_item;

_cal_item cal_item[CAL_NUM] = {
	{ 400, 240 },
	{ 20, 20 },
	{ 780, 20 },
	{ 780, 460 },
	{ 20, 460 }
};

char *cal_txt[CAL_NUM] = {"Center", "Left up", "Right up", "Right down", "Left down"};
	
volatile _TSC2046_Cal_Configs _vcal = {(double)TSC2046_WIDTH / 4096, (double)TSC2046_HEIGHT / 4096, 0, 0, CAL_MAGIC};

U8 Is_Touching(void);

/**< Circular Buffer Types */
typedef unsigned char INT8U;
typedef int KeyType;
typedef struct
{
   int writePointer; /**< write pointer */
   int readPointer;  /**< read pointer */
   int size;         /**< size of circular buffer */
   KeyType keys[0];    /**< Element of circular buffer */
   KeyType lastkey;
} CircularBuffer;
CircularBuffer* KeyQue;
 
/**< Init Circular Buffer */
static CircularBuffer* CircularBufferInit(CircularBuffer** pQue, int size)
{
        int sz = size*sizeof(KeyType)+sizeof(CircularBuffer);
        *pQue = (CircularBuffer*) malloc(sz);
        if(*pQue)
        {
            (*pQue)->size=size;
            (*pQue)->writePointer = 0;
            (*pQue)->readPointer  = 0;
        }
        return *pQue;
}
 
inline bool CircularBufferIsFull(CircularBuffer* que)
{
     return ((que->writePointer + 1) % que->size == que->readPointer);
}
 
inline bool CircularBufferIsEmpty(CircularBuffer* que)
{
     return (que->readPointer == que->writePointer);
}
 
inline bool CircularBufferEnque(CircularBuffer* que, KeyType k)
{
	if(CircularBufferIsFull(que)==true)
		return false;
	CRITICAL_ENTER();
	que->lastkey = k;
	que->keys[que->writePointer] = k;
    que->writePointer++;
    que->writePointer %= que->size;
	CRITICAL_EXIT();
    return true;
}
 
inline bool CircularBufferDeque(CircularBuffer* que, KeyType* pK)
{
	if(CircularBufferIsEmpty(que)==true)
		return false;
	CRITICAL_ENTER();
	*pK = que->keys[que->readPointer];
    que->readPointer++;
    que->readPointer %= que->size;
	CRITICAL_EXIT();
    return true;
}

inline void CircularBufferClear(CircularBuffer* que)
{
	CRITICAL_ENTER();
	que->writePointer = 0;
	que->readPointer  = 0;
	CRITICAL_EXIT();
}

void disp_calibration(int nIndex)
{
	set_draw_target(getbackframe());
	draw_rectfill(0, 0, 800, 480, WHITE);
	afl_draw_text("font/font_20.fnt", cal_txt[nIndex], nIndex > 2 ? 100 : 0,  nIndex > 2 ? 100 : 0, BLUE);
	draw_circle(cal_item[nIndex].x, cal_item[nIndex].y, 10, BLUE);
	draw_line(cal_item[nIndex].x - 20, cal_item[nIndex].y, cal_item[nIndex].x + 20, cal_item[nIndex].y,  RED);
	draw_line(cal_item[nIndex].x, cal_item[nIndex].y - 20, cal_item[nIndex].x, cal_item[nIndex].y + 20, RED);
	flip();
}

void SPI_pin_init()
{
*R_PAF4 &= ~(0xf<<12);
*R_PAF4 |= 0x5<<12; //spi_sck1, spi_cs1
*R_PAF5 &= ~(0xf<<0);
*R_PAF5 |= 0x5<<0; //spi_miso1, spi_mosi1
}

static bool get_touchxy_cur(int* x, int* y)
{
	bool ret = false;
	
	//if(Is_Touching())	// TEST
	{
		int tx = TSC2046_Get_Position_X();
		int ty = TSC2046_Get_Position_Y();
		if(tx > -1 && ty > -1 && tx < TSC2046_WIDTH && ty < TSC2046_HEIGHT)
		{			
			*x = tx;
			*y = ty;
			ret = true;
		}
	}
	
	return ret;
}

bool get_touchxy_buffered(int* x, int* y)
{
	KeyType key;
	if(CircularBufferDeque(KeyQue,&key)==false)
		return false;
	*x = key>>16;
	*y = key&0xffff;
	return true;
}

static bool bKeyBuffered = false;

bool get_touchxy(int* x, int* y)
{
	if(bKeyBuffered)
	{
		//only buffered last data
		if(CircularBufferIsEmpty(KeyQue)==true)
			return false;
		CRITICAL_ENTER();
		//clear queue
		*x = KeyQue->lastkey>>16;
		*y = KeyQue->lastkey&0xffff;
		CRITICAL_EXIT();
		CircularBufferClear(KeyQue);
		return true;
	}
	else
	{
		return get_touchxy_cur(x,y);
	}
}

/**
 * communicate via SPI interface
 *  args
 *    U8 command:  Control byte; send to TSC2046
 *  return
 *    U16:         raw value from TSC2046
 */
// read value
U16 TSC2046_Read(U8 command)
{
  // receive
  U16 value = 0;
  U8 buf[2] = {0, 0};

  // if 8bit mode
  if (command & TSC2046_CB_8BIT)
  {
	spi_master_xfer(SPI_CH0, &command, 1, buf, 1, 0);
    value = buf[0];
  }
  else
  {
	spi_master_xfer(SPI_CH0, &command, 1, buf, 2, 0);
    // [0] = {x 11 10 9 8 7 6 5}
    // [1] = {4  3  2 1 0 x x x} x = dummy fill
    value = ((buf[0] & 0x7F) << 5) | ((buf[1] >> 3) & 0x1F);
  }

  return value;
}

/**
 * Reducing Analog Input Noise in Touch Screen Systems
 * http://www.ti.com/lit/an/sbaa155a/sbaa155a.pdf
 *  args
 *   U8 command: Control byte
 *   U8 maxSample: maximum number of sampling
 *  return
 *   S16: if -1, error, or, 8bit 0-(2^8-1) / 12bit 0-(2^12-1)
 */
S16 TSC2046_Read_Filter(U8 command, U8 maxSample)
{
  if (maxSample < 1)
  {
    return -1;
  }

  S16 result = 0, i = 0;
  U16 buf[maxSample];

#if TSC2046_SAMPLING_MODE == 0
/*  
  // simple average
  U32 value = 0;
  while (++i <= maxSample && Is_Touching())
  {
    value += TSC2046_Read(command);
  }
  result = value / i;
*/
	U32 value = 0;
	U16 avr;
	while (1)
	{
//		if(Is_Touching())
		{
			buf[i] = TSC2046_Read(command);
			if(buf[i] < 1 || buf[i] > 4095) continue;
			value += buf[i++];
		}
		if(i >= maxSample)
			break;
	}
	avr = (double)value / maxSample;
	// 평균보다 오차가 큰 것 제외
	int validcnt = 0;
	U32 x = 0;
	for(i = 0; i < maxSample; i++)
	{
		if( ((avr + TSC2046_DIF) > buf[i]) && ((avr - TSC2046_DIF) < buf[i]))
		{
			x += buf[i];
			validcnt++;
		}
	}
	if(validcnt < maxSample - (maxSample / 3) )
	{
		result = -1;
	}
	else
	{
		result = (double)x / validcnt;
	}
#elif TSC2046_SAMPLING_MODE == 1
  // weighted average
//  for (i = 0; i < maxSample && Is_Touching(); i++)
  for (i = 0; i < maxSample; i++)
  {
    buf[i] = TSC2046_Read(command);
  }
  if (i < 2)
  {
    result = -1;
  }
  else
  {
    U8 j;
    U32 t = 0;
    for (j = 1; j < i - 1; j++)
    {
      t += TSC2046_Read(command);
    }
    result = t / (i - 2);
  }
#elif TSC2046_SAMPLING_MODE == 2
  // median
//  for (i = 0; i < maxSample && Is_Touching(); i++)
  for (i = 0; i < maxSample; i++)
  {
    buf[i] = TSC2046_Read(command);
  }
  // sort
  S16 temp, n = i, j;
  for (i = 0; i < n - 1; i++)
  {
    for (j = i + 1; j < n; j++)
    {
      if (buf[j] < buf[i])
      {
        temp = buf[i];
        buf[i] = buf[j];
        buf[j] = temp;
      }
    }
  }
  // get median
  i = n / 2;
  if (n % 2 == 0)
  {
    result = (buf[i] + buf[i + 1]) / 2;
  }
  else
  {
    result = buf[i];
  }
#elif TSC2046_SAMPLING_MODE == 3
  // averaging the closest data
//  for (i = 0; i < maxSample && Is_Touching(); i++)
  for (i = 0; i < maxSample; i++)
  {
    buf[i] = TSC2046_Read(command);
  }
  // diff
  int n = i - 1, diff[n];
  for (i = 0; i < n; i++)
  {
    diff[i] = abs(buf[i + 1] - buf[i]);
  }
  // search minimum diff
  int di = -1, dm = 4096;
  for (i = 0; i < n; i++)
  {
    if (dm > diff[i])
    {
      dm = diff[i];
      di = i;
    }
  }
  // set average
  result = (buf[di] + buf[di + 1]) / 2;

#elif TSC2046_SAMPLING_MODE == 4
  // pressure
  U16 z1 = TSC2046_Read(TSC2046_CB_Z1_POSITION),
           z2 = TSC2046_Read(TSC2046_CB_Z2_POSITION),
           x = TSC2046_Read(TSC2046_CB_X_POSITION),
           q = command & TSC2046_CB_8BIT ? 256 : 4096,
           rx = 1000;// Rx X-plate resistance, temporary
  // when z1 == 0, released
  S16 pressure = z1 > 0 ? rx * x / q * (z2 / z1 - 1) : -1;
  // if p<th, error
  result = pressure > TSC2046_PRESSURE_THRESHOLD ? TSC2046_Read(command) : -1;
#endif

  return result;
}

void _TSC2046_Load_Cal_Data()
{
	at24cxx_eeprom_read(ADDR_VCAL, (u8 *)&_vcal, sizeof(_vcal));
	if(_vcal.magic != CAL_MAGIC)
		TSC2046_Calibration();
    debugprintf("LoadCal>>scaleX=%lf, scaleY=%lf, offsetX=%d, offsetY=%d\r\n", _vcal.scaleX, _vcal.scaleY, _vcal.offsetX, _vcal.offsetY);
}

void _TSC2046_Save_Cal_Data()
{
    debugprintf("SaveCal>>scaleX=%lf, scaleY=%lf, offsetX=%d, offsetY=%d\r\n", _vcal.scaleX, _vcal.scaleY, _vcal.offsetX, _vcal.offsetY);
	_vcal.magic = CAL_MAGIC;
	at24cxx_eeprom_write(ADDR_VCAL, (u8 *)&_vcal, sizeof(_vcal));
}

#define MAX_CAL		5

void TSC2046_Init()
{
  if((*R_GP4ILEV & (0x01<<5)) == 0)	// SW2 detected
		TSC2046_Calibration();
	
  _TSC2046_Load_Cal_Data();
}

// three point calibration
void TSC2046_Calibration()
{
	lcdon();
	debugprintf("Start Calibration...\r\n");

	//  while (!Is_Touching());
	//  while (Is_Touching());

	// generate marker points
	U16 points[MAX_CAL][2] = {
	  {400, 240},
	  {20, 20},
	  {780, 20},
	  {780, 460},
	  {20, 460},
	};
	S16 values[MAX_CAL][2];
 
	int i = 0;
	int j = 0;
	while (i < MAX_CAL)
	{
		disp_calibration(i);

		debugprintf("Please touch marker... %d, %d\r\n", points[i][0], points[i][1]);

		// wait release
		while (Is_Touching());

		// read
		while (!Is_Touching());

		for( j = 0; j < 100; j++)
		{
			values[i][0] = TSC2046_Read_Filter(TSC2046_COMMAND_READ_X, TSC2046_CAL_MAX_SAMPLE);
			values[i][1] = TSC2046_Read_Filter(TSC2046_COMMAND_READ_Y, TSC2046_CAL_MAX_SAMPLE);
			delayms(10);
		}
		// check value
		if (values[i][0] > 0 && values[i][1] > 0)
		{
			debugprintf("%d, %d\r\n",  values[i][0], values[i][1]);
			i++;
		}
		else
		{
			debugprintf("Touch error(%d,%d), please retry.\r\n", values[i][0], values[i][1]);
		}
	}

	debugprintf("Calibration completed.\r\n");
  
	// scale
	double sx = 0, sy = 0;
	double dpx,dpy,dvx,dvy, sxdiv = 0, sydiv = 0;

	for (i = 2; i < MAX_CAL; i++)
	{
	dpx = points[i][0] - points[1][0];
	dvx = values[i][0] - values[1][0];
	dpy = points[1][1] - points[i][1];
	dvy = values[1][1] - values[i][1];

	if (dpx != 0 && dvx != 0)
	{
	  sx += fabs(dpx / dvx);
	  sxdiv++;
	}
	if (dpy != 0 && dvy != 0)
	{
	  sy += fabs(dpy / dvy);
	  sydiv++;
	}
	}
	sx /= sxdiv;
	sy /= sydiv;

	// offset
	U16 minx = 4096, miny = 4096;
	for (i = 0; i < MAX_CAL; i++)
	{
		if (minx > values[i][0])
		{
			minx = values[i][0];
		}
		if (miny > values[i][1])
		{
			miny = values[i][1];
		}
	}
	double ox = (double)((double)minx * sx) - points[1][0];
	double oy = (double)((double)miny * sy) - points[1][1];

	// save
	_vcal.scaleX = sx;
	_vcal.scaleY = sy;
	_vcal.offsetX = (S16)ox;
	_vcal.offsetY = (S16)oy;
	_TSC2046_Save_Cal_Data();

	set_draw_target(getbackframe());
	draw_rectfill(0, 0, 800, 480, WHITE);
	afl_draw_text("font/font_20.fnt", "Finish Calibration!", 100, 100, BLUE);
	flip();
	delayms(1000);
  
	// reboot
	{
		void (*entryfp)();
		dcache_invalidate_way();
		entryfp = (void(*)())*(U32*)0x0; 
		entryfp();
	}
}

S16 TSC2046_Get_Position_X(void)
{
  S16 raw = TSC2046_Read_Filter(TSC2046_COMMAND_READ_X, TSC2046_MAX_SAMPLE);
  if (raw < 0)
  {
    return -1;
  }
#if 1	// 20210702_AGAPAO	applying calibration
  S16 v = (double)raw * _vcal.scaleX - _vcal.offsetX;
 return v < 0 ? 0 : (v < TSC2046_WIDTH ? v : TSC2046_WIDTH - 1);
#else 
 
#ifdef PANASI_D2
  S16 v = raw < 170 ? 0 : (raw - 170)*(double)TSC2046_WIDTH/3710;	// 20200331_AGAPAO for D2
#else
  S16 v = raw < 90 ? 0 : (raw - 90)*(double)TSC2046_WIDTH/(3870);
#endif  
  return v;
#endif 
}

S16 TSC2046_Get_Position_Y(void)
{
  S16 raw = TSC2046_Read_Filter(TSC2046_COMMAND_READ_Y, TSC2046_MAX_SAMPLE);

  if (raw < 0)
  {
    return -1;
  }
#if 1	// 20210702_AGAPAO applying calibration
  S16 v = TSC2046_HEIGHT - ((double)raw * _vcal.scaleY - _vcal.offsetY);
  return v < 0 ? 0 : (v < TSC2046_HEIGHT ? v : TSC2046_HEIGHT - 1);
#else 
#ifdef PANASI_D2
  S16 v = TSC2046_HEIGHT - ( (raw-170)*(double)TSC2046_HEIGHT/(3550));	// 20200331_AGAPAO for D2
#else	  
  S16 v = TSC2046_HEIGHT - ( (raw-90)*(double)TSC2046_HEIGHT/(3800-90));
#endif  
  return v;
#endif
}

#ifdef TSC2046_IRQ_EXTI_ENABLE
static void get_tcdata(void)
{
	int x = TSC2046_Get_Position_X();
	int y = TSC2046_Get_Position_Y();
	if(x < 0 || y < 0)
		return;
//	int z1 = TSC2046_Read(TSC2046_COMMAND_READ_Z1);
//	TSC2046_Read(TSC2046_COMMAND_BASE);
//	if(z1 < 10)
//		return;
	CircularBufferEnque(KeyQue,x<<16|y);
}

volatile U8 TSC2046_Touch_Status = 0;

static void irq_isr(void)
{
/*
	if(*R_EINTMOD & (F_EINTMOD_0ST) )
	{
		// Touch Up
	}
	else
	{
		// Touch Down
		debugprintf("x=%d, y=%d\r\n", TSC2046_Get_Position_X(), TSC2046_Get_Position_Y());
	}
*/	
    //TSC2046_Touch_Status = (*R_GP4ILEV & 0x01) == 0 ? TSC2046_STATUS_TOUCHING : TSC2046_STATUS_RELEASE;
    TSC2046_Touch_Status = (*R_EINTMOD & F_EINTMOD_0ST) == 0 ? TSC2046_STATUS_TOUCHING : TSC2046_STATUS_RELEASE;
	if(TSC2046_Touch_Status)
	{
		get_tcdata();
	}
}
#endif

// touch status
U8 Is_Touching(void)
{
//	return TSC2046_Touch_Status;
	return  (*R_GP4ILEV & 0x01) == 0 ? TSC2046_STATUS_TOUCHING : TSC2046_STATUS_RELEASE;
	//return (*R_EINTMOD & F_EINTMOD_0ST) == 0 ? TSC2046_STATUS_TOUCHING : TSC2046_STATUS_RELEASE;
}

void touch_init(void)
{
	// EINT GPIO
	*R_PAF4 &= ~(0x03);
	//*R_PAF4 |= F_PAF4_0_EIRQ0;
	*R_PAF4 |= F_PAF4_0_GP0;
	*R_EINTMOD = F_EINTMOD_0MOD_LOW;
	//*R_EINTMOD = F_EINTMOD_0MOD_FEDGE;

	//SPI_pin_init();

	int baud = spi_set_freq(SPI_CH0, SPI_MASTER, SPI_FREQ);
	debugprintf("SPI SCK : %d KHz\n\r", SPI_SCK(baud)/1000);

	//spi_master_init(SPI_CH0);
	//*R_SPI0CON(SPI_CH0) = SPICON_MSTR | SPICON_CPOL |SPICON_CPHA| SPICON_MSBF | SPICON_EN;
	*R_SPI0CON(SPI_CH0) = SPICON_MSTR | SPICON_MSBF | SPICON_EN;
	
	TSC2046_Init();
	

#ifdef TSC2046_IRQ_EXTI_ENABLE
	set_interrupt(INTNUM_EIRQ0, irq_isr);
	enable_interrupt(INTNUM_EIRQ0, TRUE);
	bKeyBuffered = true;
#endif	
	CircularBufferInit(&KeyQue, KEY_BUFFER_SIZE);
}
