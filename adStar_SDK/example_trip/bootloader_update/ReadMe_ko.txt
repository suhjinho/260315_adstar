이 프로그램은 기존의 bootloader 를 E-CON 없이 usb 를 통해서 SDRAM 으로 다운로드 하여 update 하는 프로그램이다.

bootloader_trip_elf_bin.c 파일은 bootloader_trip.elf.bin 파일을 c 배열로 만든 파일이다.

Update 방법:
	1. trip 보드를 USB 다운로드 모드로 부팅 한다.
	2. 프로젝트를 연다.
	3. EISC Studio 3 의 Project/Download Option 을 아래와 같이 설정 한다.
		Set Command : "xxx/pc-util/RemoteManCLI.exe"
		Set Argument: "-target adstar -frun 0x20000000 $(TargetPath).bin -exit"
	4. Project / Download to Target 를 실행 하면 프로그램이 SDRAM 으로 다운로드되어 실행되면서 bootloader 를 업데이트 한다.