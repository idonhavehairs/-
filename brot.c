#include <stdio.h>
#include <stdlib.h>
#include "brot.h"





#ifdef _WIN32
    #include <windows.h>
    void init_os(void) {
        SetConsoleOutputCP(65001); // 한글 출력 깨짐 방지
        SetConsoleCP(65001);       // 한글 입력 깨짐 방지
    }
    void wait_ms(int ms) {//쉰다
         Sleep(ms); 
    }
    void clear(void) {//지운다
         system("cls"); 
    }
#else
    #include <unistd.h>
    void init_os(void) {}          // 리눅스는 추가 설정 불필요
    void wait_ms(int ms) { usleep(ms * 1000); }
    void clear(void) { system("clear"); }
#endif

void say(const char* text) {//하나씩 쪼게서 출력하는놈
    for (int i = 0; text[i] != '\0'; i++) {
        putchar(text[i]);
        fflush(stdout);
        wait_ms(20);
    }
}