Demo_select project를 build하면 생성되는 binary 크기가 461KByte로

내부 Flash에 bootloader와 같이 writing될 수 없다.

bootloader 영역 80KByte + Demo_select binary size 461KByte = 541KByte

대신 이미지를 Nand Flash에 복사하 듯이 생성 된 Demo_select binary 파일을 boot.bin으로 이름을 변경 한뒤

Nand Flash에 복사한 후 bootloader mode 중 USER DEFINE mode로 부팅을 하면 

바로 실해되는 것을 확인할 수 있다.

좀 더 자세한 내용은 doc폴더의 adStar_SDK_Reference_Manual의 3.1.2.라 User Define Mode를 참고하면 된다.