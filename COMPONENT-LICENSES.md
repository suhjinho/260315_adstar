# 구성요소별 라이선스와 권리 고지

이 저장소는 Duo-RF 앱, adStar SDK, 외부 라이브러리와 장치 리소스를 함께 담고 있다. 저장소 전체에 공통으로 적용되는 라이선스는 확인되지 않았다. 아래 목록은 `7dfd7c5`의 파일에 들어 있는 고지를 요약한다. 개별 파일의 원문과 해당 권리자와의 계약이 적용 범위를 정한다.

## 앱, SDK 및 부트로더

| 구성요소와 근거 | 확인한 내용 |
| --- | --- |
| Duo-RF 앱 · [main.c](ADSTAR/main.c), [afl_font.c](ADSTAR/afl_font.c) | Acrowell의 2020년 저작권 및 권리 유보 고지가 있다. 이 헤더에서 수정·재배포 허락은 확인되지 않았다. |
| 관리자·암호 화면 · [WndAdminMode.h](ADSTAR/WndAdminMode.h), [WndPassword.c](ADSTAR/WndPassword.c), [WndPassword.h](ADSTAR/WndPassword.h) | **세 파일 모두 회사 기밀이며 서면 라이선스 계약에 따라서만 제공된다는 고지**가 있다. 원문의 회사 표기는 `Huons Mdeical Co.Ltd.`이다. 공개·재배포가 허용되는지는 해당 계약에서 확인해야 한다. |
| RF 설정 화면 · [WndRFConfig.c](ADSTAR/WndRFConfig.c) | 2025년 권리 유보 고지만 있고 그 문구에는 권리자가 명시되지 않았다. 작성자 표기만으로 재배포 조건을 정할 수 없다. |
| adStar SDK·보드 초기화·드라이버 · [EGL 소스](adStar_SDK/lib_src/egl/egl_base.c), [ADC 헤더](adStar_SDK/include/adstar/adc.h), [앱 초기화 코드](ADSTAR/startup/adStarInit.c), [EEPROM 드라이버](ADSTAR/driver/at24cxx_eeprom.c) | Advanced Digital Chips의 저작권 고지가 있고 일부 파일은 보증·책임을 제한한다. 이 파일들의 재배포 권한은 공급사 SDK 계약에서 확인해야 한다. SDK에 포함된 외부 코드의 조건은 아래에 따로 표시했다. |
| D4V 부트로더 · [main.c](bootloader_D4V/main.c), [rsp_main.c](bootloader_D4V/rsp_main.c), [SDK의 대응 예제](adStar_SDK/example/bootloader_D4/) | 부트로더는 SDK 소스와 FatFs 파일을 직접 포함한다. `rsp_main.c` 및 두 링크 스크립트는 SDK 예제의 대응 파일과 내용이 같다. 배포 범위는 포함된 파일별 고지와 SDK 계약을 함께 확인해야 한다. |

## 외부 라이브러리와 예제

| 구성요소와 원문 | 확인한 조건 |
| --- | --- |
| FatFs R0.09 · [ff.c](adStar_SDK/lib_src/fatfs/ff.c) | ChaN의 고지에 따라 사용·수정·재배포할 수 있다. 소스를 재배포할 때 저작권 고지를 보존한다. 부트로더가 직접 포함하는 파일 중 하나다. |
| libmad 0.15.1b · [COPYRIGHT](adStar_SDK/lib_src/libmad-0.15.1b-source/COPYRIGHT), [COPYING](adStar_SDK/lib_src/libmad-0.15.1b-source/COPYING) | Underbit Technologies. GPL v2 또는 이후 버전(`GPL-2.0-or-later`)을 선택할 수 있다. 앱은 `libmad.a`를 링크 입력으로 지정한다. 이 라이브러리가 포함된 바이너리를 배포할 때는 해당 버전의 소스 제공 조건도 확인한다. |
| libpng 1.5.4 · [LICENSE](adStar_SDK/lib_src/lpng154/LICENSE), [png.h](adStar_SDK/lib_src/lpng154/png.h) | 동봉된 libpng 라이선스가 적용된다. 출처를 오인시키지 않고 변경한 소스를 구분하며, 소스 배포본에 고지를 보존한다. 두 고지가 다르면 `png.h`가 우선한다. |
| libpng 부속 예제 · [gregbook/LICENSE](adStar_SDK/lib_src/lpng154/contrib/gregbook/LICENSE), [pngminus/README](adStar_SDK/lib_src/lpng154/contrib/pngminus/README) | `gregbook`은 광고 표시 조건을 포함한 BSD 유사 조건과 GPL v2 이상 중에서 선택할 수 있다. `pngminus`는 모든 복사본에 저작권 고지를, 부속 문서에 저작권·허가 고지를 요구한다. |
| zlib 1.2.5 · [zlib.h](adStar_SDK/lib_src/zlib-1.2.5/zlib.h) | zlib 라이선스. 원작의 출처를 정확히 표시하고 변경한 소스는 구분한다. 소스 배포본에서 고지를 삭제하거나 바꿀 수 없다. |
| JPEG 헤더 · [jversion.h](adStar_SDK/include/libjpg/jversion.h), [jpeglib.h](adStar_SDK/include/libjpg/jpeglib.h) | Independent JPEG Group(IJG) 8d 헤더는 원 배포본의 README에 수록된 사용·배포 조건을 참조한다. 해당 헤더 폴더에는 그 README가 없다. 외부에서 준비하는 `libjpeg.a`는 실제 공급본의 출처·조건을 확인한다. |
| USB 호스트 저장장치 코드 · [usb_storage.c](adStar_SDK/lib_src/usb_host/usb_storage.c), [USB 호스트 헤더 폴더](adStar_SDK/include/usb_host/) | `usb_storage.c`와 `usb_host.h`, `part.h`, `scsi.h`, `usb_defs.h`는 GPL v2 이상을 명시한다. 다른 호스트 드라이버는 파일별 고지를 확인한다. |
| FreeRTOS 예제 · [커널 고지](adStar_SDK/example/FreeRTOS/FreeRTOS/include/FreeRTOS.h), [데모 파일 예](adStar_SDK/example/FreeRTOS/Demo/Minimal/AltBlckQ.c) | 커널 V7.0.0은 GPL v2와 별도의 FreeRTOS 예외 조항을 명시한다. 일부 데모에는 V5.4.1이 표시돼 있으므로 각 파일과 해당 배포본의 예외 조건을 확인한다. |
| Micrium µC/OS-III 예제 · [cpu.h](adStar_SDK/example/uCOS-III/uC-CPU/AE32000/gcc/cpu.h), [os_cfg.h](adStar_SDK/example/uCOS-III/uC-Example/Ex_1/os_cfg.h) | 해당 고지에는 등록된 라이선스 보유자에게 소스를 제공하며, 제3자 소스 배포에는 권한 있는 Micrium 대표자의 서면 허가가 필요하다고 적혀 있다. |
| Windows USB 지원 파일 · [CDC 설치 정보](adStar_SDK/example/usb_virtual_com/adStar_cdc.inf), [WinUSB 헤더](adStar_SDK/example/usb_bulk/usb_bulk_test_win32/usb_bulk_test_win32/WinUSB/winusb.h) | CDC 설치 파일에는 Microsoft·Recursion 저작권과 ADC 수정 이력이, WinUSB 헤더에는 Microsoft 고지가 있다. 재배포 조건은 해당 드라이버·개발 키트 배포본에서 확인한다. |

## 폰트, 이미지, 바이너리 및 문서

| 구성요소와 근거 | 확인한 내용 |
| --- | --- |
| [비트맵 폰트](FileSystem/font/) | `.fnt` 메타데이터에는 Berlin Sans FB(`bell_12` 등), BellGothic Blk BT(`bell_48`), Arial(`font_20` 등)이 표시돼 있다. 이름 표기만으로 글리프 이미지(`.tga`)의 임베딩·재배포 허가를 확인할 수 없다. 원본 서체와 비트맵 배포에 적용되는 계약을 확인한다. |
| [UI 이미지와 리소스](FileSystem/) | BMP·PNG·SUF 이미지와 리소스 묶음 `FileSystem (2).zip`의 공통 재배포 고지는 확인되지 않았다. 로고·화면 그래픽 등은 원본 제작자·공급자의 사용 범위를 확인한다. |
| 앱·부트로더 바이너리 · [앱 출력](ADSTAR/output/), [부트로더 출력](bootloader_D4V/output/) | 추적 중인 `ADSTAR/output/boot.bin`과 `FileSystem/boot.bin`은 내용이 같다. 이 파일들과 `bootloader.elf.bin`의 배포 가능 범위는 실제로 포함된 코드·라이브러리와 적용 계약에 따라 확인한다. |
| [SDK 문서](adStar_SDK/doc/) 및 [PC 유틸리티 자료](adStar_SDK/pc-util/) | 영문 [SDK Reference Manual](adStar_SDK/doc/adStar_SDK_Reference_Manual_en.pdf) PDF 4쪽과 [EGL Manual](adStar_SDK/doc/EGL_MANUAL_en.pdf) PDF 3쪽에는 Advanced Digital Chips의 서면 허가 없는 문서 복제를 제한하는 고지가 있다. 다른 설명서와 도구에는 각각의 배포 조건을 확인한다. |
