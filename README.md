# Duo-RF R15 UI 펌웨어 빌드

Duo-RF 사용자 인터페이스를 adStar 보드용으로 빌드하는 방법이다. 앱 프로젝트는 [ADSTAR/RFI.epx](ADSTAR/RFI.epx)이고, 기본 산출물은 `ADSTAR/output/boot`와 `ADSTAR/output/boot.bin`이다. 앱, SDK, 폰트와 이미지에는 서로 다른 권리 고지가 있으므로 사용·배포 범위는 [구성요소별 라이선스 안내](COMPONENT-LICENSES.md)에서 확인한다.

## 1. 빌드 환경 준비

- Windows용 **EISC Studio 3**와 **AE32000 크로스 툴체인**이 필요하다. 프로젝트는 `ae32000-elf-gcc`, `ae32000-elf-as`, `ae32000-elf-ar`, `ae32000-elf-objcopy` 등을 사용한다. 아래 zlib·libpng 명령은 같은 툴체인과 `make`, `cp`, `ae32000-elf-ranlib`를 찾을 수 있는 빌드 셸에서 실행한다.
- **AE32000 대상 `libjpeg.a`를 별도로 준비한다.** 이 저장소에는 [IJG 8d 헤더](adStar_SDK/include/libjpg/jversion.h)가 있지만 JPEG 구현 소스나 정적 라이브러리는 들어 있지 않다. 해당 헤더와 ABI가 맞는 라이브러리를 사용 권한이 있는 SDK 배포본이나 기존 빌드 환경에서 확보한다. 새 체크아웃만으로는 앱의 최종 링크에 필요한 파일이 모두 갖춰지지 않는다.
- `ADSTAR/`와 `adStar_SDK/`는 같은 상위 폴더에 둔다. 소스와 프로젝트 파일에 대소문자가 다른 경로 표기가 있어 아래 절차는 대소문자를 구분하지 않는 Windows 파일시스템을 기준으로 한다. 새 체크아웃의 루트에서 다음 PowerShell 명령으로 정적 라이브러리와 중간 산출물의 디렉터리를 준비한다.

```powershell
$buildDirs = @(
    'adStar_SDK/lib', 'adStar_SDK/lib_src/obj',
    'adStar_SDK/lib_src/libmad-0.15.1b-source/libmad/obj',
    'adStar_SDK/lib_src/libmad-0.15.1b-source/libmad/output',
    'ADSTAR/lib', 'ADSTAR/obj', 'ADSTAR/output'
)
New-Item -ItemType Directory -Force -Path $buildDirs | Out-Null
```

## 2. 정적 라이브러리 5개 준비

아래 표의 결과물을 `adStar_SDK/lib/`에 모은다. [SDK에 동봉된 안내](adStar_SDK/Readme_ko.txt)는 SDK 프로젝트를 `lib/adstar.epx`로 표기하지만, 이 저장소에 있는 프로젝트는 **`lib_src/adStar.epx`**이다.

| 결과 파일 | 프로젝트 또는 빌드 방법 |
| --- | --- |
| `libadStar.a` | EISC Studio 3에서 [adStar.epx](adStar_SDK/lib_src/adStar.epx)를 열고 **Build → Build Project**를 실행한다. 프로젝트의 출력은 `adStar_SDK/lib/libadStar.a`이다. |
| `libz.a` | 저장소 루트에서 `make -C adStar_SDK/lib_src/zlib-1.2.5 libz.a`를 실행한다. [Makefile](adStar_SDK/lib_src/zlib-1.2.5/Makefile)이 생성한 파일을 SDK의 `lib/`에 복사한다. |
| `libpng.a` | zlib를 준비한 뒤 루트에서 `make -C adStar_SDK/lib_src/lpng154 -f makefile.ae32000 libpng.a`를 실행한다. [AE32000용 Makefile](adStar_SDK/lib_src/lpng154/makefile.ae32000)의 복사 대상은 SDK의 `lib/`이다. |
| `libmad.a` | EISC Studio 3에서 [libmad.epx](adStar_SDK/lib_src/libmad-0.15.1b-source/libmad/libmad.epx)를 열고 **Build → Build Project**를 실행한다. 출력 설정이 SDK의 `lib/libmad.a`를 가리킨다. |
| `libjpeg.a` | 1단계에서 준비한 타깃용 파일을 `adStar_SDK/lib/libjpeg.a`로 둔다. |

앱은 `../adStar_SDK/lib`를 검색 경로로 등록하지만, [실제 링크 입력](ADSTAR/Makefile.mk)은 앱 폴더 기준 `lib/libadStar.a` 등 다섯 개의 **파일 경로**다. 루트에서 다음 PowerShell 명령을 실행하면 빠진 파일의 이름을 확인하고, 모두 준비됐을 때 앱이 찾는 위치에 복사할 수 있다.

```powershell
$libraries = 'libadStar.a', 'libjpeg.a', 'libmad.a', 'libpng.a', 'libz.a'
$missing = $libraries | Where-Object { -not (Test-Path -LiteralPath "adStar_SDK/lib/$_" -PathType Leaf) }
if ($missing) { throw "SDK에 없는 라이브러리: $($missing -join ', ')" }
foreach ($library in $libraries) {
    Copy-Item -LiteralPath "adStar_SDK/lib/$library" -Destination 'ADSTAR/lib/'
}
```

## 3. 앱 빌드 및 확인

1. EISC Studio 3에서 [ADSTAR/RFI.epx](ADSTAR/RFI.epx)를 열고 **Build → Build Project**를 실행한다. 프로젝트가 SDK 헤더, USB 대용량 저장장치 예제의 `mass_stor.c`, [RAM 링크 스크립트](ADSTAR/startup/adstar_ram.ld)를 상대 경로로 참조한다.
2. 빌드 로그에서 `Linking...`과 `Generating binary file...` 단계의 성공을 확인한다. 전자는 ELF 실행 파일 `ADSTAR/output/boot`를 만들고, 후자는 `objcopy -O binary`로 `ADSTAR/output/boot.bin`을 생성한다. 두 파일은 Git에도 포함되어 있으므로, 새 빌드는 **이번 실행의 로그와 산출물 수정 시각**으로 확인한다.
3. `lib/lib*.a`를 찾지 못하면 2단계에서 준비한 파일이 **`ADSTAR/lib/`**에 있는지 확인한다. 프로젝트 트리의 `afl_layout.h`는 헤더 목록에만 남아 있으며 현재 체크아웃의 앱 소스에서 이를 포함하는 곳은 확인되지 않았다.

[bootloader_D4V/bootloader_D4.epx](bootloader_D4V/bootloader_D4.epx)는 독립된 부트로더 프로젝트다. [FileSystem/](FileSystem/)에는 실행 시 사용하는 UI 리소스와 기존 바이너리가 들어 있다. 앱 빌드의 출력 위치는 `ADSTAR/output/`이다.

이 절차는 프로젝트 파일과 Makefile의 입력·출력 경로를 대조해 작성했다. 문서 작성 환경에서는 EISC Studio 3, AE32000 크로스 컴파일러와 타깃용 JPEG 라이브러리를 확인하지 못해 새 바이너리의 빌드 및 보드 동작은 검증하지 못했다.
