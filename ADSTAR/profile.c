/****************************************************************************
 *
 * Copyright 2020 Acrowell All Rights Reserved.
 * Filename : profile.c
 * Date : 2020-01-16
 * Author : bskim
 * Description : save and load profile to memory function implementation
 *                      memory key long press and short press handler
 ****************************************************************************/

/****************************************************************************
* Included Files
****************************************************************************/
#include "profile.h"
#include "driver/at24cxx_eeprom.h"

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/
#define ADDR_SUCTION_DATA		80
#define RFI_MAGIC	0x80

/****************************************************************************
 * Global Variables
 ****************************************************************************/
/*
typedef struct
{
    bool sound;			// 1
    u8 vacuum;		// 2
    u8 injector;			// 3
    u8 flowrate;		// 4
    u8 syringe;			// 5
    u8 totalshot;		// 6
    u8 rflevel;			// 7
    u8 rftime;			// 8
    u8 magic;			// 9
} _parameter;
*/
_parameter g_Index[3] =
{
    {true, 0, 0, 0, 0, 0, 0, 0, RFI_MAGIC},
    {true, 0, 0, 0, 0, 0, 0, 0, RFI_MAGIC},
    {true, 0, 0, 0, 0, 0, 0, 0, RFI_MAGIC}
};

/****************************************************************************
 * Function Implementations
 ****************************************************************************/

bool save_frame(void)
{
    FIL memory;
    UINT bw = 0;
    bool res = false;
    static int frame_count = 0;
    SURFACE* frame = getfrontframe();
    char filename[8];
    sprintf(filename, "p%d.raw",frame_count);
    if(f_open(&memory, filename, FA_CREATE_ALWAYS | FA_WRITE) == FR_OK)
    {
        if(f_write(&memory, frame->pixels, 800*480*4, &bw ) == FR_OK)
            res = true;
        f_close(&memory);
    }
    debugprintf("write frame buffer p%d\r\n", frame_count);
    frame_count++;
    return res;
}

bool save_current_profile( const int nTreatMode )
{
    bool bResult = false;

    if(nTreatMode == MODE_INJECT_ONLY)
        bResult = save_memory( MEM_IDX_MODE0_LAST_TREAT );
    else if(nTreatMode == MODE_INJECT_RF)
//        bResult = save_memory( MEM_IDX_MODE1_LAST_TREAT );
        bResult = save_memory( MEM_IDX_MODE0_LAST_TREAT );		// 20250501 - for M9R
    else if(nTreatMode == MODE_RF_ONLY)
        bResult = save_memory( MEM_IDX_MODE2_LAST_TREAT );

    return bResult;
}

bool load_last_profile( const int nTreatMode )
{
    bool bResult = false;

    if(nTreatMode == MODE_INJECT_ONLY)
        bResult = load_memory( MEM_IDX_MODE0_LAST_TREAT );
    else if(nTreatMode == MODE_INJECT_RF)
//        bResult = load_memory( MEM_IDX_MODE1_LAST_TREAT );
        bResult = load_memory( MEM_IDX_MODE0_LAST_TREAT );		// 20250501 - for M9R
    else if(nTreatMode == MODE_RF_ONLY)
        bResult = load_memory( MEM_IDX_MODE2_LAST_TREAT );

    return bResult;
}

#ifdef PROFILE_EEPROM
// 20200723_AGAPAO
void ensure_parameter(_parameter *stparam, int param)
{
    switch(param)
    {
        case SOUND:
            if(stparam->sound != true && stparam->sound != false)
                stparam->sound = true;
            break;
        case VACUUM:
            if(stparam->vacuum >= MAX_VACUUM_INDEX)
                stparam->vacuum = 0;
            break;
        case INJECTOR:
            if(stparam->injector >= MAX_INJECTOR_INDEX)
                stparam->injector = 0;
            break;
        case FLOWRATE:
            if(stparam->flowrate >= MAX_FLOWRATE_INDEX)
                stparam->flowrate = 0;
            break;
        case SYRINGE:
            if(stparam->syringe >= MAX_SYRINGE_INDEX)
                stparam->syringe = 0;
            break;
        case TOTALSHOT:
            if(stparam->totalshot >= MAX_TOTALSHOT_INDEX)
                stparam->totalshot = 0;
            break;
        case RFLEVEL:
            if(stparam->rflevel >= MAX_RFLEVEL_INDEX)
                stparam->rflevel = 0;
            break;
        case RFTIME:
            if(stparam->rftime >= MAX_RFTIME_INDEX)
                stparam->rftime = 0;
            break;

    }
}

void ensure_parameters(_parameter *stparam)
{
    // check sound
    ensure_parameter(stparam, SOUND);
    // check vacuum
    ensure_parameter(stparam, VACUUM);
    // check injector
    ensure_parameter(stparam, INJECTOR);
    // check flowrate
    ensure_parameter(stparam, FLOWRATE);
    // check syringe
    ensure_parameter(stparam, SYRINGE);
    // check totalshot
    ensure_parameter(stparam, TOTALSHOT);
    // check rflevel
    ensure_parameter(stparam, RFLEVEL);
    // check rftime
    ensure_parameter(stparam, RFTIME);
}

// to do : save index value to memory
bool save_memory(int memory_index)
{
    bool res = false;
    int nSize = sizeof(_parameter);
    _parameter temp_value;
    debugprintf(" size %d \r\n", nSize);
    if( (memory_index < 0) || (memory_index > MEM_MAX_IDX) )
    {
        return false;
    }

    if ( (memory_index >= MEM_IDX_MODE0_LAST_TREAT) && (memory_index <= MEM_IDX_MODE0_M5) )	// Injection Only Mode
    {
        memcpy(&temp_value, &g_Index[0], nSize);
    }
    else if ( (memory_index >= MEM_IDX_MODE1_LAST_TREAT) && (memory_index <= MEM_IDX_MODE1_M5) )	// Injection + RF Mode
    {
        memcpy(&temp_value, &g_Index[1], nSize);
    }
    else if ( (memory_index >= MEM_IDX_MODE2_LAST_TREAT) && (memory_index <= MEM_IDX_MODE2_M5) )	// RF Only Mode
    {
        memcpy(&temp_value, &g_Index[2], nSize);
    }

    temp_value.sound = true;	// 20200913_AGAPAO - don't save sound by requesting of panasi


    ensure_parameters(&temp_value);

    if(at24cxx_eeprom_write(memory_index * nSize, (u8 *)&temp_value, nSize) == nSize)
    {
        res = true;
    }

    return res;
}

// to do : load index value to memory
bool load_memory(int memory_index)
{
    bool res = false;
    int nSize = sizeof(_parameter);
    int nTmpMemoryReadSize = 0;
    _parameter temp_value = {true, 0, 0, 0, 0, 0, 0, 0, 0};

    if( (memory_index < 0) || (memory_index > MEM_MAX_IDX) )
    {
        return false;
    }

    nTmpMemoryReadSize = at24cxx_eeprom_read(memory_index * nSize, (u8 *)&temp_value, nSize);

    if( nSize == nTmpMemoryReadSize )
    {
        if(temp_value.magic == RFI_MAGIC)
        {
            if(memory_index == 0)
            {
                temp_value.sound = true;	// 20200913_AGAPAO - default sound ON by requesting of panasi
            }
            else
            {
                temp_value.sound = g_Index[GetTreatMode()].sound;
            }

            ensure_parameters( &temp_value ); // 20200723_AGAPAO

            if ( (memory_index >= MEM_IDX_MODE0_LAST_TREAT) && (memory_index <= MEM_IDX_MODE0_M5) )	// Injection Only Mode
            {
                memcpy( &g_Index[0], &temp_value, nSize );
            }
            else if ( (memory_index >= MEM_IDX_MODE1_LAST_TREAT) && (memory_index <= MEM_IDX_MODE1_M5) )	// Injection + RF Mode
            {
                memcpy( &g_Index[1], &temp_value, nSize );
            }
            else if ( (memory_index >= MEM_IDX_MODE2_LAST_TREAT) && (memory_index <= MEM_IDX_MODE2_M5) )	// RF Only Mode
            {
                memcpy( &g_Index[2], &temp_value, nSize );
            }
            res = true;
        }
    }

    if(res == false)
    {
        memset(&temp_value, 0, sizeof(temp_value));
        temp_value.sound = true;
        temp_value.magic = RFI_MAGIC;

        if ( (memory_index >= MEM_IDX_MODE0_LAST_TREAT) && (memory_index <= MEM_IDX_MODE0_M5) )	// Injection Only Mode
        {
            memcpy( &g_Index[0], &temp_value, nSize );
        }
        else if ( (memory_index >= MEM_IDX_MODE1_LAST_TREAT) && (memory_index <= MEM_IDX_MODE1_M5) )	// Injection + RF Mode
        {
            memcpy( &g_Index[1], &temp_value, nSize );
        }
        else if ( (memory_index >= MEM_IDX_MODE2_LAST_TREAT) && (memory_index <= MEM_IDX_MODE2_M5) )	// RF Only Mode
        {
            memcpy( &g_Index[2], &temp_value, nSize );
        }

        save_memory(memory_index);
        res = true;
    }

    return res;
}

#endif	// PROFILE_EEPROM


void afl_set_idex_value( int parameter, int value )
{
    TREATMENT_MODE sTreatMode = GetTreatMode();

    if ( sTreatMode < 0 || sTreatMode >= TREAT_MODE_NONE )
        return;

    // 20250430
    if( sTreatMode == MODE_INJECT_RF)
		sTreatMode = MODE_INJECT_ONLY;
	
    switch( parameter )
    {
        case SYRINGE:
            g_Index[sTreatMode].syringe = value;
            save_current_profile( sTreatMode );
            break;
        case VACUUM:
            g_Index[sTreatMode].vacuum = value;
            save_current_profile( sTreatMode );
            break;
        case INJECTOR:
            g_Index[sTreatMode].injector = value;
            save_current_profile( sTreatMode );
            break;
        case FLOWRATE:
            g_Index[sTreatMode].flowrate = value;
            save_current_profile( sTreatMode );
            break;
        case RFLEVEL:
            g_Index[sTreatMode].rflevel = value;
            save_current_profile( sTreatMode );
            break;
        case RFTIME:
            g_Index[sTreatMode].rftime = value;
            save_current_profile( sTreatMode );
            break;
        case TOTALSHOT:
            g_Index[sTreatMode].totalshot= value;
            save_current_profile( sTreatMode );
            debugprintf("system mode : %d, total count  : %d\r\n", sTreatMode, value);	//bskim test code 230223
            break;
        case SOUND:
            g_Index[sTreatMode].sound = value;
            save_current_profile( sTreatMode );
            break;
    }

} /* [END] afl_set_idex_value() */

int afl_get_idex_value( const int parameter, const int sInTreatMode )
{
    int n32Result = -1;

    if ( sInTreatMode < 0 || sInTreatMode >= TREAT_MODE_NONE )
        return n32Result;

	TREATMENT_MODE sTreatMode = sInTreatMode;

    // 20250430
    if( sTreatMode == MODE_INJECT_RF)
		sTreatMode = MODE_INJECT_ONLY;

    switch(parameter)
    {
        case SYRINGE:
            n32Result = g_Index[sTreatMode].syringe;
            break;
        case VACUUM:
            n32Result = g_Index[sTreatMode].vacuum;
            break;
        case INJECTOR:
            n32Result = g_Index[sTreatMode].injector;
            break;
        case FLOWRATE:
            n32Result = g_Index[sTreatMode].flowrate;
            break;
        case RFLEVEL:
            n32Result = g_Index[sTreatMode].rflevel;
            break;
        case RFTIME:
            n32Result = g_Index[sTreatMode].rftime;
            break;
        case TOTALSHOT:
            n32Result = g_Index[sTreatMode].totalshot;
            break;
        case SOUND:
            n32Result = g_Index[sTreatMode].sound;
            break;
    }
    return n32Result;
}

