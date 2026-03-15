# RF Config 팝업 윈도우 추가 & 메인 화면 RF TIME 영역 수정 가이드

## 개요

| 항목 | AS-IS | TO-BE |
|------|-------|-------|
| RF TIME 영역 | 단일 값 "500ms" | 3줄 표시: ON 150 / OFF 50 / PLS 5 |
| RF TIME 클릭 | 값 순환 (cycle) | RF Config 팝업 열기 |
| RF Config 팝업 | 없음 | ON-TIME, OFF-TIME, PULSE +/- 조절 + OK |
| dsPIC 프로토콜 | `Rt%03d` (단일) | `Ro%03d` + `Re%03d` + `Rc%03d` |

## 신규 파일

- `WndRFConfig.h` — RF Config 헤더
- `WndRFConfig.c` — RF Config 구현

---

## 수정이 필요한 헤더 파일들

### 1. `button.h` — 버튼 ID 추가

기존 버튼 enum 마지막에 추가:

```c
// ============ RF Config Popup Buttons (신규) ============
BTN_RFCFG_ONTIME_DN,    // ON-TIME minus
BTN_RFCFG_ONTIME_UP,    // ON-TIME plus
BTN_RFCFG_OFFTIME_DN,   // OFF-TIME minus
BTN_RFCFG_OFFTIME_UP,   // OFF-TIME plus
BTN_RFCFG_PULSE_DN,     // PULSE minus
BTN_RFCFG_PULSE_UP,     // PULSE plus
BTN_RFCFG_OK,           // OK confirm

// ALL_BTN_NUM 값도 업데이트 필요!
```

> ⚠️ `ALL_BTN_NUM` 값을 반드시 증가시켜야 합니다 (현재 + 7).


### 2. `window.h` — 윈도우 ID 추가

기존 윈도우 enum에 추가:

```c
WIN_IDX_RF_CONFIG,      // RF Config Popup Window (신규)
```

그리고 extern 선언:

```c
extern EGL_HANDLE g_hwnd_RFConfig;
```


### 3. `common.h` 또는 `profile.h` — 파라미터 enum 추가 (선택)

프로필 저장이 필요한 경우:

```c
// 기존 enum에 추가
RFONTIME,    // RF ON-TIME index (0~14)
RFOFFTIME,   // RF OFF-TIME index (0~4)
RFPULSE,     // RF Pulse Count index (0~4)
```

---

## 기존 소스 파일 수정 사항

### 4. `window.c` 수정

#### 4-1. 전역 변수 추가 (상단)

```c
EGL_HANDLE g_hwnd_RFConfig;     // RF Config Window Handle (신규)
```


#### 4-2. `rfi_window_create()` — RF Config 윈도우 case 추가

`case WIN_IDX_ERROR:` 다음에 추가:

```c
    case WIN_IDX_RF_CONFIG:     // RF Config Popup Window
        g_hwnd_RFConfig = egl_create_window("Win_RFConfig");
        if ( win_bg != NULL )
            egl_window_set_bg(g_hwnd_RFConfig, win_bg);
        else
            egl_window_set_color( g_hwnd_RFConfig, MAKE_RGB888(50, 50, 55) );
        bResultMakeWnd = TRUE;
        break;
```


#### 4-3. `get_window_handle()` — RF Config 윈도우 case 추가

```c
    case WIN_IDX_RF_CONFIG:
        return g_hwnd_RFConfig;
```


#### 4-4. `ShowRFTime()` 수정 — 기존 함수를 새 함수로 교체

**기존 `ShowRFTime()` 전체를 다음으로 교체:**

```c
void ShowRFTime()
{
    /* 
     * [TO-BE] RF TIME 영역에 ON/OFF/PLS 3줄 표시
     * ShowRFParam()은 WndRFConfig.c에 구현됨
     */
    ShowRFParam();
}
```

또는, `ShowRFTime()` 함수를 그대로 두고 `UpdateScreen()`에서 호출 변경:


#### 4-5. `UpdateScreen()` 수정

```c
void UpdateScreen()
{
    ShowMode();
    ShowSyringe();
    ShowOneDose();
    ShowTotalShot();
    ShowFlowRate();
    ShowVacuum();
    ShowRFLevel();
    ShowRFParam();      // ← ShowRFTime() 대신 ShowRFParam() 호출
}
```


#### 4-6. `Init_RFIMain()` 수정 — BTN_RFTIME 이미지 초기화 변경

기존 코드:
```c
afl_change_button_face(BTN_RFTIME, "btn_normal.bmp", "btn_press.bmp", 
                       "rftime_no_100ms_a.bmp", "rftime_no_100ms_p.bmp", 20, 45);
```

변경:
```c
/* RF TIME 버튼: face text 없이 base만 설정 (3줄 텍스트는 ShowRFParam()에서 처리) */
afl_change_button_face(BTN_RFTIME, "btn_normal.bmp", "btn_press.bmp", NULL, NULL, 0, 0);
```


### 5. `button.c` 수정

#### 5-1. include 추가 (상단)

```c
#include "WndRFConfig.h"
```


#### 5-2. `normal_callback()` — BTN_PRESSED에서 RF TIME 반복 로직 제거

기존 `case BTN_RFTIME:` (BTN_PRESSED 내부):
```c
    case BTN_RFTIME:
        g_accel_count = 0;
        g_timer_param_repeat = afl_timer_set(600, TIMER_ONCE, ...);
        break;
```

변경:
```c
    case BTN_RFTIME:
        /* [TO-BE] RF Config 팝업 열기 (롱프레스 반복 제거) */
        break;
```


#### 5-3. `normal_callback()` — BTN_CLICKED에서 RF TIME 클릭 로직 변경

기존 `case BTN_RFTIME:` (BTN_CLICKED 내부):
```c
    case BTN_RFTIME:    // RF Time
    {
        if(g_timer_param_repeat >= 0)
        {
            afl_timer_stop(g_timer_param_repeat);
            g_timer_param_repeat = -1;
        }
        if(g_accel_count == 0)
        {
            int nRFTime = afl_get_idex_value(RFTIME, GetTreatMode());
            nRFTime++;
            nRFTime%=MAX_RFTIME_INDEX;
            afl_set_idex_value(RFTIME, nRFTime);
            ShowRFTime();
            SendParamCmd(RFTIME, GetTreatMode());
        }
    }
    break;
```

변경:
```c
    case BTN_RFTIME:    // [TO-BE] RF Config 팝업 열기
    {
        if(g_timer_param_repeat >= 0)
        {
            afl_timer_stop(g_timer_param_repeat);
            g_timer_param_repeat = -1;
        }
        /* RF 모드일 때만 팝업 열기 */
        if(GetTreatMode() != MODE_INJECT_ONLY)
        {
            ShowRFConfigPopup();
        }
    }
    break;
```


#### 5-4. `normal_callback()` — RF Config 팝업 버튼 핸들러 추가

BTN_CLICKED switch문 안에 (기존 case들 뒤에) 추가:

```c
    /* ============ RF Config Popup Buttons ============ */
    case BTN_RFCFG_ONTIME_DN:
    case BTN_RFCFG_ONTIME_UP:
    case BTN_RFCFG_OFFTIME_DN:
    case BTN_RFCFG_OFFTIME_UP:
    case BTN_RFCFG_PULSE_DN:
    case BTN_RFCFG_PULSE_UP:
    case BTN_RFCFG_OK:
        RFConfig_ButtonHandler(button_id, event);
        break;
```

그리고 BTN_PRESSED switch문 안에도 동일하게:

```c
    case BTN_RFCFG_ONTIME_DN:
    case BTN_RFCFG_ONTIME_UP:
    case BTN_RFCFG_OFFTIME_DN:
    case BTN_RFCFG_OFFTIME_UP:
    case BTN_RFCFG_PULSE_DN:
    case BTN_RFCFG_PULSE_UP:
    case BTN_RFCFG_OK:
        RFConfig_ButtonHandler(button_id, event);
        break;
```


### 6. `command.c` 수정

#### 6-1. include 추가

```c
#include "WndRFConfig.h"
```


#### 6-2. `sendInitValueCmd()` — RF Config 파라미터 포함

기존 INJECT_RF, RF_ONLY 모드 sprintf 부분에 RF Config 추가:

```c
BOOL sendInitValueCmd( const int sInTreatMode )
{
    BOOL bRet;
    char bCmd[MAX_CMD_BUF + 1];
    int nMode = afl_get_idex_value(INJECTOR, sInTreatMode);
    int nFlowRate = afl_get_idex_value(FLOWRATE, sInTreatMode);
    int nSyringeType = afl_get_idex_value(SYRINGE, sInTreatMode);
    int nTotalShot = afl_get_idex_value(TOTALSHOT, sInTreatMode);
    int nVacLevel = afl_get_idex_value(VACUUM, sInTreatMode);
    int nRfLevel = afl_get_idex_value(RFLEVEL, sInTreatMode);
    /* int nRfTime = afl_get_idex_value(RFTIME, sInTreatMode); -- 기존 제거 */

    // [TO-BE] RF Config 값 가져오기
    int nRfOnTime  = GetRFOnTimeMs();
    int nRfOffTime = GetRFOffTimeMs();
    int nRfPulse   = GetRFPulseCount();

    if ( sInTreatMode == MODE_INJECT_ONLY)
        sprintf(bCmd, "Dm%03dIi%03dIf%03dIs%03dIt%03dIp%03d",
                sInTreatMode, nMode, nFlowRate, nSyringeType,
                (nTotalShot + 1) * 10, nVacLevel);
    else if( sInTreatMode == MODE_INJECT_RF)
        sprintf(bCmd, "Dm%03dIi%03dIf%03dIs%03dIt%03dIp%03dRp%03dRo%03dRe%03dRc%03d",
                sInTreatMode, nMode, nFlowRate, nSyringeType,
                (nTotalShot + 1) * 10, nVacLevel, nRfLevel,
                nRfOnTime, nRfOffTime, nRfPulse);
    else if( sInTreatMode == MODE_RF_ONLY)
        sprintf(bCmd, "Dm%03dIi%03dIt%03dIp%03dRp%03dRo%03dRe%03dRc%03d",
                sInTreatMode, nMode,
                (nTotalShot + 1) * 10, nVacLevel, nRfLevel,
                nRfOnTime, nRfOffTime, nRfPulse);

    bRet = sendUartCmd(bCmd, strlen(bCmd));
    return bRet;
}
```

> ⚠️ dsPIC 측 프로토콜도 'Ro', 'Re', 'Rc' 명령어를 수신하도록 업데이트 필요


#### 6-3. `SendParamCmd()` — RFTIME 명령 삭제 또는 수정

기존 RFTIME case를 제거하거나 RF Config 전체를 전송하도록 변경:

```c
    case RFTIME:
        /* [TO-BE] 개별 RFTIME 전송 대신 SendRFConfigCmd() 사용 */
        /* 이 case는 더 이상 사용하지 않음 */
        break;
```


### 7. `main.c` 수정

#### 7-1. include 추가

```c
#include "WndRFConfig.h"
```


#### 7-2. `main_state()` — Init 단계에서 RF Config 윈도우 초기화

STATE_INTRO → EV_INTRO_FINISH 처리 부분에서, `Init_RFIMain()` 호출 이후에:

```c
case STATE_INTRO:
    if(ev.event == EV_INTRO_FINISH)
    {
        // ... 기존 코드 ...
        Init_RFIMain();
        Init_Hidden();
        Init_ErrorWnd();
        Init_RFConfigWnd();     // ← 추가: RF Config 팝업 초기화
        set_lcd_brightness(10);
        // ...
    }
    break;
```


### 8. `frame.c` 수정 (선택)

dsPIC에서 RF Config 응답을 수신하는 경우, frame_layer()에 새 프로토콜 파싱 추가:

```c
// RF Config 응답 수신 (필요 시)
case 'R':
{
    sscanf(pData, "%03d", &iValue);
    switch(cType)
    {
        case 'o':   // RF ON-TIME 응답
            SetRFConfigIndex(RF_CFG_ONTIME, RF_ONTIME_INDEX(iValue));
            break;
        case 'e':   // RF OFF-TIME 응답
            SetRFConfigIndex(RF_CFG_OFFTIME, RF_OFFTIME_INDEX(iValue));
            break;
        case 'c':   // RF Pulse 응답
            SetRFConfigIndex(RF_CFG_PULSE, RF_PULSE_INDEX(iValue));
            break;
    }
}
break;
```


### 9. `profile.c` 수정 (프로필 저장 기능 추가 시)

#### 9-1. `_parameter` 구조체 확장

```c
typedef struct
{
    bool sound;
    u8 vacuum;
    u8 injector;
    u8 flowrate;
    u8 syringe;
    u8 totalshot;
    u8 rflevel;
    u8 rftime;          // 기존 (하위 호환용으로 유지)
    u8 rf_ontime;       // 신규: ON-TIME index (0~14)
    u8 rf_offtime;      // 신규: OFF-TIME index (0~4)
    u8 rf_pulse;        // 신규: PULSE index (0~4)
    u8 magic;           // 반드시 마지막
} _parameter;
```

> ⚠️ 구조체 크기가 변경되므로 EEPROM 데이터 호환성이 깨집니다.
> magic 값 검증으로 인해 구버전 데이터는 자동으로 기본값으로 초기화됩니다.

#### 9-2. 기본값 초기화 업데이트

```c
_parameter g_Index[3] =
{
    {true, 0, 0, 0, 0, 0, 0, 0, 14, 4, 4, RFI_MAGIC},
    {true, 0, 0, 0, 0, 0, 0, 0, 14, 4, 4, RFI_MAGIC},
    {true, 0, 0, 0, 0, 0, 0, 0, 14, 4, 4, RFI_MAGIC}
};
```

#### 9-3. `afl_get_idex_value()` / `afl_set_idex_value()` 확장

```c
// afl_get_idex_value() 에 추가
case RFONTIME:
    n32Result = g_Index[sTreatMode].rf_ontime;
    break;
case RFOFFTIME:
    n32Result = g_Index[sTreatMode].rf_offtime;
    break;
case RFPULSE:
    n32Result = g_Index[sTreatMode].rf_pulse;
    break;

// afl_set_idex_value() 에 추가
case RFONTIME:
    g_Index[sTreatMode].rf_ontime = value;
    save_current_profile( sTreatMode );
    break;
case RFOFFTIME:
    g_Index[sTreatMode].rf_offtime = value;
    save_current_profile( sTreatMode );
    break;
case RFPULSE:
    g_Index[sTreatMode].rf_pulse = value;
    save_current_profile( sTreatMode );
    break;
```

#### 9-4. `ensure_parameter()` 범위 체크 추가

```c
case RFONTIME:
    if(stparam->rf_ontime > 14)
        stparam->rf_ontime = 14;
    break;
case RFOFFTIME:
    if(stparam->rf_offtime > 4)
        stparam->rf_offtime = 4;
    break;
case RFPULSE:
    if(stparam->rf_pulse > 4)
        stparam->rf_pulse = 4;
    break;
```

---

## 필요한 BMP 리소스 파일

### 메인 화면용 (이미 준비됨)
| 파일명 | 크기 | 용도 |
|--------|------|------|
| main_on.bmp | 37×21 | "ON" 라벨 |
| main_off.bmp | ~ | "OFF" 라벨 |
| main_pls.bmp | ~ | "PLS" 라벨 |
| main_1.bmp ~ main_5.bmp | 33×21 | Pulse 값 |
| main_10.bmp ~ main_150.bmp | 33×21 | Time 값 |

### 팝업용 (이미 준비됨)
| 파일명 | 용도 |
|--------|------|
| popup_1.bmp ~ popup_5.bmp | Pulse 표시 |
| popup_10ms.bmp ~ popup_150ms.bmp | Time 표시 |

### 추가 제작 필요
| 파일명 | 용도 | 비고 |
|--------|------|------|
| btn_rfcfg_ok_a.bmp | OK 버튼 normal | 디자인 제작 필요 |
| btn_rfcfg_ok_p.bmp | OK 버튼 pressed | 디자인 제작 필요 |
| popup_lbl_ontime.bmp | "ON-TIME" 라벨 | 선택 (afl_draw_text로 대체 가능) |
| popup_lbl_offtime.bmp | "OFF-TIME" 라벨 | 선택 |
| popup_lbl_pulse.bmp | "PULSE" 라벨 | 선택 |

---

## dsPIC 프로토콜 변경 사항

### 기존 (AS-IS)
```
Rt%03d    RF Time index (0~9)
```

### 변경 (TO-BE)
```
Ro%03d    RF ON-TIME   (값: 10~150, ms 단위)
Re%03d    RF OFF-TIME  (값: 10~50, ms 단위)
Rc%03d    RF Pulse Count (값: 1~5)
```

### sendInitValueCmd에서 전송 형식
```
RF Only:    Dm{mode}Ii{injector}It{totalshot}Ip{vacuum}Rp{rflevel}Ro{ontime}Re{offtime}Rc{pulse}
Inject+RF:  Dm{mode}Ii{injector}If{flowrate}Is{syringe}It{totalshot}Ip{vacuum}Rp{rflevel}Ro{ontime}Re{offtime}Rc{pulse}
```

---

## 컴파일 체크리스트

1. [ ] `button.h` — 새 버튼 ID 7개 추가, ALL_BTN_NUM 업데이트
2. [ ] `window.h` — WIN_IDX_RF_CONFIG 추가, extern g_hwnd_RFConfig
3. [ ] `WndRFConfig.h` / `WndRFConfig.c` — 신규 파일 추가
4. [ ] `window.c` — rfi_window_create, get_window_handle, ShowRFTime 수정
5. [ ] `button.c` — normal_callback() 수정 (RF TIME + 팝업 버튼)
6. [ ] `command.c` — sendInitValueCmd() RF Config 포함
7. [ ] `main.c` — Init_RFConfigWnd() 호출 추가
8. [ ] Makefile에 WndRFConfig.c 추가
9. [ ] BMP 리소스 파일을 NAND 파일시스템에 복사
10. [ ] dsPIC 펌웨어에서 Ro/Re/Rc 명령어 파싱 추가

---

## 좌표 미세 조정 안내

`WndRFConfig.c` 상단의 `#define` 값으로 좌표를 조정할 수 있습니다:

```c
/* 메인 화면 RF param 위치 (BTN_RFTIME 영역 내부) */
int base_x = 474;    // ← 좌우 조정
int base_y = 335;    // ← 상하 조정

/* 팝업 버튼/표시 위치 */
#define RFCFG_COL1_CX  270   // ON-TIME 열 중심 X
#define RFCFG_COL2_CX  400   // OFF-TIME 열 중심 X
#define RFCFG_COL3_CX  560   // PULSE 열 중심 X
#define RFCFG_BTN_Y    155   // 버튼 Y 위치
```

실제 BMP 크기에 맞춰 조정하세요.
