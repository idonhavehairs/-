#include "valjean.h" // 공통 엔진
#include "book1.h"   // 1부 1권 챕터 헤더
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    initTerminal();
    srand((unsigned int)time(NULL));

    Player player = {50, 0, 1, 0};

    // 타이틀 화면
    clearScreen();
    printf("LES MISERABLES\n\n1. Begin\n2. Continue\n> ");
    int start = 0;
    scanf("%d", &start);
    while (getchar() != '\n');
    if (start == 1) playBook1(&player);
    if (start == 2) loadGame(&player);

    // 미션 번호에 따라 해당 챕터 실행
    if (player.mission == 1) {
        playBook1(&player);
    }
    if (player.mission == 2) { 
        playBook2(&player); 
    }

    
   

    return 0;
}
