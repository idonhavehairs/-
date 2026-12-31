#include <stdio.h>
#include "brot.h"
#include "pain.h"


void story(){

    init_os();
    char choice = '0'; // 선택 번호를 저장할 변수

    printf("엔터를 누르면 게임을 시작합니다.\n");
    getchar();
    clear();

    say("나에게는 일곱 명의 어린 조카가 있다.\n");
    wait_ms(800);
    say("며칠째 아무것도 먹지 못해, 굶주림에 지쳐 \n쓰러져 가는 아이들...\n\n");
    wait_ms(1500);

    say("차가운 겨울밤, 빵집 유리창 너머로 갓 구운 \n바게트가 보인다.\n");
    wait_ms(1200);
    say("저 빵 하나만 있으면 아이들을 살릴 수 있다.\n\n");
    wait_ms(1500);

    say("훔쳐야 한다.\n");
    wait_ms(1000);
    say("....하지만 과연 그것이 옳은 일일까.\n");
    wait_ms(1000);
    say("빵집 주인 역시 땀 흘려 빚은 빵을 잃고\n피눈물을 흘릴 텐데...\n\n");
    wait_ms(1800);

    say("선택할 수조차 없는 이 굶주림이, 너무나 고통\n스럽다...\n");
    wait_ms(1500);

    while(1){
        printf("\n1.미안하지만 유리창을 깨고 들어간다\n");
        printf("2.사람은 사랑으로 사는것인데...(망설인다)\n");
        printf(">");
        scanf(" %c", &choice);
        while (getchar() != '\n');
        if(choice == '1'||choice == '2'){
            if(choice == '1'){
                clear();
                wait_ms(500);
                say("저놈 잡아라!!\n");
                break;
            }
            if(choice=='2'){
                clear();
                wait_ms(2000);
                say("어쩔수가 없다 가슴이 조여들고 부끄럽다...\n");
                wait_ms(1000);
                say("결국에는 훔칠수밖에 없다....");
                break;
            }
            clear();
            printf("잘못된 값이 입력됨");
        }
    }
    wait_ms(2000);
    clear();
    say("그후 나는 경찰에 잡혀 5년형을 선고받았지만\n2차례의 탈옥에 의해 19년형이 선고되었다.\n");
    wait_ms(1000);
    say("나는 명백히 잘못을 저지른것이 맞다.하지만\n19년형 그것이 사람을 좋게 바꿀수있을까?\n");
    wait_ms(1000);
    say("춥다... 출소후에도 나에게는 범죄자라는\n노란 꼬리표가 생겼다.\n");
    wait_ms(800);
    say("이 산악마을 디뉴는 왜이리 추울까...사람들의\n마음도 차가운걸까..\n");
    wait_ms(900);
    say("\n나는 여관, 국밥집, 심지어....개집에서\n 조차도 쫓겨났다\n");
    wait_ms(800);
    say("\n저기에 잠기지 않은 집이보인다\n");

    choice = '0';

    while (1) {
       printf("1. 문을 두드린다\n2. 몰래 들어간다\n>");
        scanf(" %c", &choice);
        while (getchar() != '\n');

        // 잘못된 입력이면 바로 다시 처음으로!
        if (choice != '1' && choice != '2') {
            clear();
            printf("잘못된 값이 입력됨\n");
            continue;
        }

        // 여기부터는 무조건 '1' 또는 '2'인 상태만 남음
        if (choice == '1') {
            say("거기 누구 없소!\n");
        } else {
            say("살금살금 한걸음마다 가슴이 찢어진다...\n");
        }
        break;
    }

    
    say("어서오게 형제여 좀쉬었다 가게나\n");
    

}