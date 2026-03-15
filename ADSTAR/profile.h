#ifndef __PROFILE_H__
#define __PROFILE_H__

/****************************************************************************
 * Included Files
 ****************************************************************************/
#include "adStar.h"
#include "common.h"
/****************************************************************************
* Pre-processor Definitions
****************************************************************************/
//#define PROFILE_FILEBASED
#define PROFILE_EEPROM


#define MEM_IDX_MODE0_LAST_TREAT 		(0)
#define MEM_IDX_MODE0_M1 					(1)
#define MEM_IDX_MODE0_M2 					(2)
#define MEM_IDX_MODE0_M3 					(3)
#define MEM_IDX_MODE0_M4 					(4)
#define MEM_IDX_MODE0_M5 					(5)
#define MEM_IDX_MODE1_LAST_TREAT  		(6)
#define MEM_IDX_MODE1_M1  					(7)
#define MEM_IDX_MODE1_M2  					(8)
#define MEM_IDX_MODE1_M3  					(9)
#define MEM_IDX_MODE1_M4  					(10)
#define MEM_IDX_MODE1_M5  					(11)
#define MEM_IDX_MODE2_LAST_TREAT  		(12)
#define MEM_IDX_MODE2_M1  					(13)
#define MEM_IDX_MODE2_M2  					(14)
#define MEM_IDX_MODE2_M3  					(15)
#define MEM_IDX_MODE2_M4  					(16)
#define MEM_IDX_MODE2_M5  					(17)
#define MEM_CNT_MODE0_M1TO5				(MEM_IDX_MODE0_M5 - MEM_IDX_MODE0_LAST_TREAT)
#define MEM_CNT_MODE1_M1TO5				(MEM_IDX_MODE1_M5 - MEM_IDX_MODE1_LAST_TREAT)
#define MEM_CNT_MODE2_M1TO5				(MEM_IDX_MODE2_M5 - MEM_IDX_MODE2_LAST_TREAT)
#define MEM_MAX_IDX						(MEM_IDX_MODE2_M5)

#define MEM_IDX_ADMIN_NFC					(30) 			// ++smlee21 	20220109
#define MEM_IDX_ADMIN_DERMA				(31) 			// ++smlee21 	20220109

#define MEM_IDX_PRESSURE_TBL				(200)


#define MAX_VACUUM_INDEX					(10)
#define MAX_INJECTOR_INDEX					(4)
#define MAX_FLOWRATE_INDEX				(3)
#define MAX_SYRINGE_INDEX					(10)
#define MAX_TOTALSHOT_INDEX				(14)
#define MAX_RFLEVEL_INDEX					(10)
#define MAX_RFTIME_INDEX					(9)

/****************************************************************************
 * Global Variables
 ****************************************************************************/
typedef struct
{
    bool sound;			// 1
    u8 vacuum;			// 2
    u8 injector;			// 3
    u8 flowrate;			// 4
    u8 syringe;			// 5
    u8 totalshot;			// 6
    u8 rflevel;				// 7
    u8 rftime;				// 8
    u8 magic;				// 9
} _parameter;

typedef struct
{
    U16 value[7];
    U16 magic;
} _suction_data;

/****************************************************************************
 * Function Implementations
 ****************************************************************************/
bool save_current_profile( const int nTreatMode );
bool load_last_profile( const int nTreatMode );
bool save_memory(int memory_index);
bool load_memory(int memory_index);
int afl_get_idex_value( const int parameter, const int sInTreatMode );
void afl_set_idex_value(int parameter, int value);
bool save_frame(void);
#endif //__PROFILE_H__
