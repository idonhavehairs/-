#include <stdio.h>
#include <time.h>
#include "pain.h"


int main(){

    init_os();

    printf("<<장발장:너 참 불쌍타>>\n");
    time_t start_time = time(NULL); //게임중 휴식 장려 타이머 시작

    printf("엔터를 누르면 게임을 시작합니다.\n");
    getchar();
    clear();
    story();
    
    time_t now = time(NULL);
    int elapsed_sec = (int)difftime(now, start_time);//시작 시각으로 지금을 빼서 지난 시간을 구한다
    int elapsed_min = elapsed_sec / 60;
    // 50분(3000초) 이상 지났으면 휴식 알림 출력
    if (elapsed_sec >= 3000) {
        printf("\n[알림] 50분이 지났습니다! 당신에게는 아직 배움이 끝없이 많이 남았지만 다음을 위해 쉬어야 합니다.\a\n");
    }




    return(0);
}