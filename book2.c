#include "book2.h"
#include <stdio.h>
#include <stdlib.h>


// 1부 후반부 본편 실행 함수
void playBook2(Player *p) {
    clearScreen();
    guiltEffect(p); // 1권에서 경고를 무시했다면 환청 출력

    // NPC 데이터 정의 (자베르 경감, 팡틴)
    NPC javert = {
        "Inspector Javert",
        "Monsieur Madeleine, the town respects your mercy.",
        "Once a convict, always a convict. I know your eyes, 24601."
    };
    NPC fantine = {
        "Fantine",
        "God bless you, Monsieur... Please bring my sweet Cosette to me.",
        "I am dying in the dark... Why do you tremble when you look at me?"
    };

    // ====================================================
    // [장면 1] 몽트뢰유 시장 & 주교의 부고 & 팡틴 구출
    // ====================================================
    drawItemFromFile(ITEM_CANDLESTICK, p->conscience); // 간직하고 있는 은촛대 출력
    speakText("\nYears pass. Under the name Madeleine, you become the respected Mayor of Montreuil.\n");
    speakText("One morning, a newspaper reports that Bishop Myriel has passed away peacefully.\n");
    speakText("Soon after, Inspector Javert arrests a sick, desperate woman named Fantine.\n\n");

    talkNPC(p, &javert); // 양심에 따라 자베르의 의심 수위가 달라짐
    printf("\n");

    printf("1. Wear mourning clothes for the Bishop and order Javert to free Fantine.\n");
    printf("2. Stay silent to avoid drawing Javert's suspicion.\n> ");
    int c1 = 0;
    scanf("%d", &c1);
    clearBuf();
    printf("\n");

    if (c1 == 1) {
        p->conscience += 15;
        speakText("\"Release this woman at once, Inspector. She is innocent.\"\n");
        speakText("You take Fantine to the infirmary and promise to bring her daughter, Cosette.\n\n");
        talkNPC(p, &fantine);
    } else {
        p->conscience -= 20;
        speakText("....You turn away in silence as Fantine is dragged into the cold cell.\n\n");
        checkRebuke(p); // 양심 하락 시 은식기 꾸짖음 발동
    }

    printf("\n[Press Enter]");
    getchar();

    // ====================================================
    // [장면 2] 아라스 법정: 샹마티외 사건 (최고의 양심 딜레마)
    // ====================================================
    clearScreen();
    guiltEffect(p);

    drawItemFromFile(ITEM_COIN, p->conscience);
    speakText("\nJavert confesses that 'Jean Valjean' has finally been caught—\n");
    speakText("An innocent old man named Champmathieu is on trial in Arras, mistaken for you.\n");
    speakText("If you stay silent, you remain safe and wealthy. If you confess, you lose everything.\n\n");

    printf("1. Ride to Arras and confess: 'I am Jean Valjean!' (Courage Check)\n");
    printf("2. Lock your door and let the innocent man go to the galleys.\n> ");
    int c2 = 0;
    scanf("%d", &c2);
    clearBuf();
    printf("\n");

    if (c2 == 1) {
        // 양심에 따른 체감 난이도 판정 (양심이 높을수록 요구치가 낮아짐)
        int req = getDifficulty(p, 55);
        int roll = (rand() % 100) + 1;
        printf("[Courage Check: %d / Required: %d]\n\n", roll, req);

        if (roll >= req) {
            p->conscience += 25;
            speakText("You burst into the courtroom: \"I am Jean Valjean! Release that man!\"\n");
            speakText("Your name is ruined, yet your soul has never felt lighter.\n\n");
        } else {
            p->conscience -= 15;
            speakText("....Terror chokes your throat. You flee the courtroom as the gavel strikes.\n\n");
            checkRebuke(p);
        }
    } else {
        p->conscience -= 35;
        speakText("....You blow out the candle in the dark, letting another man take your chains.\n\n");
        checkRebuke(p);
    }

    printf("\n[Press Enter]");
    getchar();

    // ====================================================
    // [장면 3] 1부 엔딩 (원작 고증): 병실 체포와 팡틴의 죽음
    // ====================================================
    clearScreen();
    speakText("Back at the infirmary, Javert kicks the door open to arrest you.\n");
    speakText("\"You are under arrest, 24601! There is no Mayor Madeleine!\"\n");
    speakText("Hearing the truth, Fantine collapses in terror and breathes her last breath...\n\n");

    drawItemFromFile(ITEM_CANDLESTICK, p->conscience);
    speakText("\nYou lean over Fantine's bed and whisper a silent promise to her.\n");
    speakText("Holding the Bishop's silver candlesticks, you calmly surrender to the chains—\n");
    speakText("knowing you must escape one day to rescue her daughter, Cosette.\n\n");

    // 1부 전체 완료 처리 및 저장 (추격전은 2부로 보류!)
    clampConscience(p);
    p->mission = 3;
    p->location = 2;
    saveGame(p);

    speakText("....End of Part 1 (Fantine). Progress saved.\n");

}
