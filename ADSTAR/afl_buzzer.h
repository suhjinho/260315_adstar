#pragma once
#include "common.h"

// #define ON_EVM_BOARD

#ifndef AFL_TIMER_RESOLUTION
#define AFL_TIMER_RESOLUTION		10	// ms
#endif

// initialize afl_buzzer
void afl_init_buzzer(void);
// deinitialize afl_buzzer
void afl_deinit_buzzer(void);
// starts playing a tone with freq(Hz)
void afl_ll_start_tone(int freq);
// stops playing given note by afl_ll_start_tone
void afl_ll_stop_tone(void);

#if 1
void afl_beep_d4(void);
void afl_beep_d3(void);
void afl_beep_d2(void);
void afl_beep_save(void);
void afl_beep_blowing(void);
void afl_beep_error_d4(void);
void afl_beep_error_d3(void);
void afl_beep_error_d2(void);
void afl_beep_countout(void);
void afl_beep_timeout(void);
void afl_beep_nfc_read(void);
void afl_beep_nfc_valid(void);
void afl_beep_nfc_error(void);
void afl_beep_mute(bool flag);
bool afl_check_mute();
void afl_beep_complete(void);
#endif
void buzzer_pwm_init(void);
void wait_for_buzzer_to_finish(void);
void afl_buzzer_process(void);
void set_pwm_frequency(int freq);
void pwm_enable(bool enable);
void afl_beep_rf(void);
void afl_beep_rf_ready(void);
void afl_beep_error_clear(void);
void afl_beep_half(void);

