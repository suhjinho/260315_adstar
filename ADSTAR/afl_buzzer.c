#include <adstar.h>
#include "afl_buzzer.h"
#include "afl_timer.h"

#ifdef ON_EVM_BOARD
#define MPWM0_H	0	//P3.0
#else
#define MPWM0_H	3	//P3.3
#endif // ON_EVM_BOARD



#define AFL_BUZZER_STOPPED		0
#define AFL_BUZZER_START			1
#define AFL_BUZZER_PLAYING		2
#define AFL_BUZZER_CANCELING	3

typedef struct
{
    int freq;
    int duration_ms;
} sBuzzerTone;

typedef struct
{
    int 	repeat_counts;;
    sBuzzerTone* array;
} sBuzzerTones;

sBuzzerTone d4_ok_tones[] = {{1000, 200}, {0, 100}, {1500, 200}, {-1,-1}};
//sBuzzerTone d4_ok_tones[]		={{1209, 50}, {0, 50}, {1336, 50}, {-1,-1}};
sBuzzerTone d4_save_tones[]	= {{3310, 60}, {0, 60}, {2940, 70}, {-1,-1}};
sBuzzerTone d4_error_tones[]	= {{660, 150}, {0, 200}, {520, 200}, {-1,-1}};
sBuzzerTone d4_half_tones[]		= {{2940, 70}, {0, 60}, {3310, 60}, {0, 60}, {2940, 70}, {0, 60}, {3310, 60}, {-1,-1}};
// D4V Beep
sBuzzerTone d4_complete_tones[]		= {{1046, 100}, {1318, 100}, {1567, 100}, {2093, 100},{-1, -1}};	// infusion complete

//NFC related beep
sBuzzerTone d4_nfc_countout_tones[]		= {{1046, 100}, {1318, 100}, {1567, 100}, {-1, -1}};		// NFC Count exhausted
sBuzzerTone d4_nfc_timeout_tones[]		= {{2093, 100},{1567, 100}, {1318, 100},{1046, 100},{-1, -1}};	// NFC Timeout
sBuzzerTone d4_nfc_wait_beep_tones[]	= {{2000, 100}, {0, 50}, {2000, 100}, {-1, -1}};				// wait to NFC read
sBuzzerTone d4_nfc_vaild_beep_tones[]	= {{1500, 100}, {2000, 100}, {-1, -1}};						// Valid NFC Touched
sBuzzerTone d4_nfc_error_beep_tones[]	= {{2000, 100}, {0, 50}, {2000, 100}, {0, 50}, {2000, 100}, {-1, -1}};	// NFC Error Occurred
sBuzzerTone d4_rf_main_tones[]	= {{3000, 800},{-1, -1}};//, {2000, 20}, {1800, 20}, {1600, 20}, {1400, 20}, {1200, 20}, {1000, 20}, {800, 20}, {600, 20}, {400, 20}, {200, 20}, {-1, -1}};//{2550, 100}, //{2500, 20}, {2450, 20},{2400, 20}, {2350, 20}, {2300, 20}, {2200, 20}, {2100, 20}, {-1, -1}};	// NFC Error Occurred
sBuzzerTone d4_rf_ready_tones[]	= {{2400, 300},{-1, -1}};//, {2000, 20}, {1800, 20}, {1600, 20}, {1400, 20}, {1200, 20}, {1000, 20}, {800, 20}, {600, 20}, {400, 20}, {200, 20}, {-1, -1}};//{2550, 100}, //{2500, 20}, {2450, 20},{2400, 20}, {2350, 20}, {2300, 20}, {2200, 20}, {2100, 20}, {-1, -1}};	// NFC Error Occurred
sBuzzerTones d4_ok		= {1, d4_ok_tones};
sBuzzerTones d4_save	= {1, d4_save_tones};
sBuzzerTones d4_error	= {1, d4_error_tones};


sBuzzerTones d4_half					= {1, d4_half_tones};
sBuzzerTones d4_complete		= {1, d4_complete_tones};
sBuzzerTones d4_nfc_wait			= {1, d4_nfc_wait_beep_tones};
sBuzzerTones d4_nfc_timeout		= {1, d4_nfc_timeout_tones};
sBuzzerTones d4_nfc_countout	= {1, d4_nfc_countout_tones};
sBuzzerTones d4_nfc_vaild			= {1, d4_nfc_vaild_beep_tones};
sBuzzerTones d4_nfc_error		= {1, d4_nfc_error_beep_tones};
sBuzzerTones d4_rf_main					= {1, d4_rf_main_tones};
sBuzzerTones d4_rf_ready					= {1, d4_rf_ready_tones};

#define AFL_DURATION_IRQ 		HW_TIMER2
#define R_BUZZER_FREQ			(volatile unsigned int*)0x80022c08
#define R_BUZZER_DUTY			(volatile unsigned int*)0x80022c30		//fix 50%

#define APB_CLOCK					54000000 //54Mhz

bool g_sound_mute = false;
sBuzzerTone* g_d4_buzzer_set 	= 0;
static int buzzer_state				= AFL_BUZZER_STOPPED;
void set_buzzer_param(sBuzzerTones* notes);

void afl_init_buzzer(void)
{
    buzzer_pwm_init();								//++bskim test code 230323
    set_interrupt(INTNUM_TIMER2, afl_buzzer_process);
}

void afl_beep_mute(bool flag)
{
    g_sound_mute = flag;
}


bool afl_check_mute()
{
    return g_sound_mute;
}

void afl_beep_half(void)
{
	set_buzzer_param(&d4_half);
}

void afl_beep_d4(void)
{
    set_buzzer_param(&d4_ok);
}

void afl_beep_complete(void)
{
    set_buzzer_param(&d4_complete);
}

void afl_beep_save(void)
{
    set_buzzer_param(&d4_save);
}

void afl_beep_blowing(void)
{
    set_buzzer_param(&d4_save);
}

void afl_beep_error_d4(void)
{
    set_buzzer_param(&d4_error);
}

void afl_beep_rf(void)
{
	d4_rf_main_tones[0].duration_ms = (afl_get_idex_value(RFTIME, GetTreatMode())+1) * 100;
	
    set_buzzer_param(&d4_rf_main);
}

void afl_beep_rf_ready(void)
{
	set_buzzer_param(&d4_rf_ready);
}

void afl_beep_error_clear(void)
{
    set_buzzer_param(&d4_nfc_vaild);
}

void wait_for_buzzer_to_finish(void)
{
    while(buzzer_state == AFL_BUZZER_PLAYING)
    {
    }
}

/***********************************************************************************************************
	NFC related function
 ***********************************************************************************************************/
void afl_beep_nfc_read(void)
{
    set_buzzer_param(&d4_nfc_wait);
}

void afl_beep_nfc_valid(void)
{
    set_buzzer_param(&d4_nfc_vaild);
}

void afl_beep_countout(void)
{
    set_buzzer_param(&d4_nfc_countout);
}

void afl_beep_timeout(void)
{
    set_buzzer_param(&d4_nfc_timeout);
}

void afl_beep_nfc_error(void)
{
    set_buzzer_param(&d4_nfc_error);
}


/****************************************************************************
 * Bskim Buzzer code
 ****************************************************************************/
void afl_buzzer_process(void)
{
    stop_timer(HW_TIMER2);	//timer 2 , 1ms
    switch(buzzer_state)
    {
        case AFL_BUZZER_START :
            set_pwm_frequency(g_d4_buzzer_set->freq);
            //pwm_enable(TRUE);
            pwm_enable(g_d4_buzzer_set->freq > 0 ? TRUE : FALSE);
            buzzer_state = AFL_BUZZER_PLAYING;
            set_timer(HW_TIMER2, g_d4_buzzer_set->duration_ms);	//timer 2 , 1ms
            //set_timer(HW_TIMER2, 100);	//timer 2 , 1ms
            break;

        case AFL_BUZZER_PLAYING :
            g_d4_buzzer_set++;
            if(g_d4_buzzer_set->duration_ms > 0)
            {
                pwm_enable(FALSE);
                set_pwm_frequency(g_d4_buzzer_set->freq);
                pwm_enable(g_d4_buzzer_set->freq > 0 ? TRUE : FALSE);
                set_timer(HW_TIMER2, g_d4_buzzer_set->duration_ms);	//timer 2 ,rest
                //set_timer(HW_TIMER2, 100);	//timer 2 ,reset
            }
            else
            {
                buzzer_state = AFL_BUZZER_STOPPED;
                stop_timer(HW_TIMER2);
                //afl_ll_start_tone(0);
                set_pwm_frequency(0);
                pwm_enable(FALSE);
            }
            break;
    }
}

void set_buzzer_param(sBuzzerTones* notes)
{
    if(afl_check_mute() == FALSE)
    {
        g_d4_buzzer_set = notes->array;
        //buzzer_state = AFL_BUZZER_START;
        //set_timer(HW_TIMER2, 1);	//timer 2 , 1ms
        pwm_enable(FALSE);
        set_pwm_frequency(g_d4_buzzer_set->freq);
        pwm_enable(TRUE);
        buzzer_state = AFL_BUZZER_PLAYING;
        //set_timer(HW_TIMER2, 100);	//timer 2 , 100ms
        set_timer(HW_TIMER2, g_d4_buzzer_set->duration_ms);	//timer 2 , reset
    }
}

void buzzer_pwm_init(void)
{
    *R_PAF3 &= ~(F_PAF3_3_GP3);
    *R_PAF3 |= F_PAF3_3_MC_PWML1;	//buzzer pin PWM

    *(volatile U32*)0x80022c00 |= 1<<6;    //mc_pwm all counter reset
    *(volatile U32*)0x80022c00 &= ~(1<<6);

    // pwm period = Clock Select (APB Clock / N) / frequence
    // Ex) System clock 108Mhz - > APB clock = 54Mhz, PWM frequenct 220Hz, Clock Select APB Clock / 16

    *(volatile U32*)0x80022c10 =(1<<9);   	 	//pwm independent output 2 ch
    //*(volatile U32*)0x80022c00 = 1<<7|0x4;   //pwm enable
}

void set_pwm_frequency(int freq)
{
    // pwm period = Clock Select (APB Clock / N) / frequence
    // Ex) System clock 108Mhz - > APB clock = 54Mhz, Clock Select APB Clock / 4
    *R_BUZZER_FREQ = (U16)((double)APB_CLOCK/ 4 / freq);			//++bskim 230324 PWM PERIOD REG
    *R_BUZZER_DUTY = (U16)((double)APB_CLOCK/ 4 / freq / 2);	//++bskim 230324 PWM DUTY REG , PERIOD/2 == duty 50%
}

void pwm_enable(bool enable)
{
    if(enable)
    {
        //*(volatile U32*)0x80022c00 = (1<<7)|(1<<6)|(0x4); //pwm enable
        *(volatile U32*)0x80022c00 = (1<<7)|(0x2); //pwm enable
    }
    else
    {
        *(volatile U32*)0x80022c00 = (1<<6)|(0x2);   //pwm disable , pwm count rest, 1/4 prescale
    }
}
