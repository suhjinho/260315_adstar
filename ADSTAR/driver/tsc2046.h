/*
 * touch.h
 */

#ifndef APPLICATION_USER_TSC2046_H_
#define APPLICATION_USER_TSC2046_H_

/**
 * Constant values for TSC2046_Read
 */

#define SPI_CH0		0
#define SPI_CH1		1

#define SPI_FREQ	125000
 
#define KEY_BUFFER_SIZE	64
 
typedef struct {
  double scaleX;
  double scaleY;
  S16 offsetX;
  S16 offsetY;
  unsigned long magic;
} _TSC2046_Cal_Configs;

/**
 * PENIRQ Configuration
 */

// Handle EXTI interrupt
//#define TSC2046_IRQ_EXTI_ENABLE

/**
 * sampling configuration
 *  mode
 *   0: Average; result = sum(N samples)/N
 *   1: Weighted Averaging; skip first and tail sample, result = sum(samples[1 to N-1])/(N-2)
 *   2: Middle Value; result = median(samples)
 *   3: Averaging the Closest Data; result = sum(closest_two_data(samples))/2
 *   4: Touch Screen Panel Pressure; if (pressure > threshold) { result = sample; }
 */
#define TSC2046_SAMPLING_MODE 0

// maximum number of sampling, for average method
#define TSC2046_MAX_SAMPLE 6

#define TSC2046_DIF	20	// 평균값 오차

// pressure threshold for mode.4
#define TSC2046_PRESSURE_THRESHOLD 0

/**
 * Calibration
 */

// calibration mode
// 0. http://www.ti.com/lit/an/slyt277/slyt277.pdf
// 1. single value N degree least squares method
// 2. Linear interpolation
#define TSC2046_CALIBRATION_MODE 0

// maximum number of sampling, while calibration
#define TSC2046_CAL_MAX_SAMPLE 30

// parameter for mode.1
#define TSC2046_CAL_DEG 3     // degree of approximation curve
#define TSC2046_CAL_POINTS 8  // number of samples

// display resolution
#define TSC2046_WIDTH  800
#define TSC2046_HEIGHT 480

/**
 * definition of Control Byte parameters
 */

#define TSC2046_CB_START_BIT    (1<<7)

// input channel, for SER/DFR mode
#define TSC2046_CB_X_POSITION   (0x5<<4)
#define TSC2046_CB_Y_POSITION   (0x1<<4)
#define TSC2046_CB_Z1_POSITION  (0x3<<4)
#define TSC2046_CB_Z2_POSITION  (0x4<<4)

// input channel, for SER mode only
#define TSC2046_CB_TEMP0 (0x0<<4)
#define TSC2046_CB_TEMP1 (0x7<<4)
#define TSC2046_CB_VBAT  (0x2<<4)
#define TSC2046_CB_AUXIN (0x6<<4)

// ADC mode
#define TSC2046_CB_12BIT (0<<3)
#define TSC2046_CB_8BIT  (1<<3)
#define TSC2046_CB_SER   (1<<2)
#define TSC2046_CB_DFR   (0<<2)

// power down configuration                 // PENIRQ
#define TSC2046_CB_PD_AFTER_CONV     (0x0) // Enabled
#define TSC2046_CB_PD_REF_OFF_ADC_ON (0x1) // Disabled
#define TSC2046_CB_PD_REF_ON_ADC_OFF (0x2) // Enabled
#define TSC2046_CB_PD_ALWAYS_POWERED (0x3) // Disabled

// command presets
#define TSC2046_COMMAND_BASE (\
    TSC2046_CB_START_BIT|\
    TSC2046_CB_12BIT|\
    TSC2046_CB_DFR|\
    TSC2046_CB_PD_AFTER_CONV \
)

#if 0		// 20200212_AGAPAO - PENIRQ enabled after all axis are gathered
#define TSC2046_COMMAND_READ_X  (TSC2046_COMMAND_BASE|TSC2046_CB_X_POSITION)
#define TSC2046_COMMAND_READ_Y  (TSC2046_COMMAND_BASE|TSC2046_CB_Y_POSITION)
#define TSC2046_COMMAND_READ_Z1 (TSC2046_COMMAND_BASE|TSC2046_CB_Z1_POSITION)
#define TSC2046_COMMAND_READ_Z2 (TSC2046_COMMAND_BASE|TSC2046_CB_Z2_POSITION)
#else
#define TSC2046_COMMAND_READ_X  (TSC2046_COMMAND_BASE|TSC2046_CB_X_POSITION | TSC2046_CB_PD_REF_OFF_ADC_ON)
#define TSC2046_COMMAND_READ_Y  (TSC2046_COMMAND_BASE|TSC2046_CB_Y_POSITION | TSC2046_CB_PD_REF_OFF_ADC_ON)
#define TSC2046_COMMAND_READ_Z1 (TSC2046_COMMAND_BASE|TSC2046_CB_Z1_POSITION | TSC2046_CB_PD_REF_OFF_ADC_ON)
#define TSC2046_COMMAND_READ_Z2 (TSC2046_COMMAND_BASE|TSC2046_CB_Z2_POSITION | TSC2046_CB_PD_REF_OFF_ADC_ON)
#endif

/**
 * Debug
 */
/* 
#define TSC2046_DEBUG
extern UART_HandleTypeDef huart1;
#define TSC2046_DEBUG_PRINT(str) {\
  HAL_UART_Transmit(&huart1, str, strlen(str), 0xff);\
}
*/
	
/**
 * Exports
 */

void touch_init(void);
void TSC2046_Init(void);

#define TSC2046_STATUS_TOUCHING 1
#define TSC2046_STATUS_RELEASE 0

U8 Is_Touching(void);

U16 TSC2046_Read(U8 command);
S16 TSC2046_Read_Filter(U8 command, U8 maxSample);
void TSC2046_Calibration(void);

S16 TSC2046_Get_Position_X(void);
S16 TSC2046_Get_Position_Y(void);

bool get_touchxy(int* x, int* y);
bool get_touchxy_buffered(int* x, int* y);

#endif /* APPLICATION_USER_TSC2046_H_ */
