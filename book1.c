#include "book1.h"
#include <stdio.h>

// 1부 1권 본편 실행 함수
void playBook1(Player *p) {
    // [장면 1] 오프닝 독백
    clearScreen();
    speakText("There was one person.\n");
    speakText("His name was Myriel.\n");
    speakText("He was kind and loved the peace of the Earth.\n");
    speakText("He helped people a lot.\n");
    speakText("....And I am Valjean. Called Jean Valjean.\n");
    speakText("I was a bad person before I met him...\n\n");

    // [장면 2] 디뉴 여관 문전박대 & 미리엘의 집 입장
    speakText("\"Get out! We have no room for a convict!\"\n");
    speakText("\"Show your yellow passport and get off my street!\"\n\n");

    speakText("....Cold. So cold.\n");
    speakText("There is a small house ahead. The door is unlocked.\n\n");

    printf("1. Sneak inside silently.\n");
    printf("2. Knock on the door.\n> ");
    int c1 = 0;
    scanf("%d", &c1);
    clearBuf();
    printf("\n");

    if (c1 == 1) {
        p->conscience -= 10;
        speakText("....Just one quiet step. Don't make a sound.\n\n");
        drawItemFromFile(ITEM_BREAD, p->conscience);
        drawItemFromFile(ITEM_SILVERWARE, p->conscience);
        speakText("\n\"Are you hungry, my brother?\"\n");
        speakText("\"Do not hide in the shadows. Sit down.\"\n");
    } else {
        p->conscience += 10;
        speakText("....Excuse me. Is anyone inside?\n\n");
        drawItemFromFile(ITEM_BREAD, p->conscience);
        speakText("\n\"Come in, come in! Warm yourself by the fire.\"\n");
    }

    printf("\n[Press Enter]");
    getchar();

    // [장면 3] 미리엘 주교의 집 안 구경하기
    clearScreen();
    speakText("The old man went back to his room.\n");
    speakText("It is so quiet here... Only the crackle of the fireplace.\n\n");

    int looking = 1;
    while (looking) {
        printf("\n1. Look at the dining table.\n");
        printf("2. Look at the mantelpiece.\n");
        printf("3. Look at the basket by the stove.\n");
        printf("4. Stop looking around.\n> ");

        int look = 0;
        scanf("%d", &look);
        clearBuf();
        printf("\n");

        if (look == 1) {
            drawItemFromFile(ITEM_SILVERWARE, p->conscience);
            speakText("\nReal silver... Heavy and shining.\n");
        } else if (look == 2) {
            drawItemFromFile(ITEM_CANDLESTICK, p->conscience);
            speakText("\nTwo silver candlesticks. Even the flame looks warm.\n");
        } else if (look == 3) {
            drawItemFromFile(ITEM_BREAD, p->conscience);
            speakText("\nFresh bread. For nineteen years, I only ate dry prison crusts.\n");
        } else if (look == 4) {
            speakText("....The night grows deep. Everyone is asleep.\n\n");
            looking = 0;
        }
    }

    // [장면 4] 한밤중의 유혹: 은식기 도난 & 주교의 용서
    speakText("Two o'clock in the morning...\n");
    speakText("The silver plates are just a few steps away.\n\n");
    drawItemFromFile(ITEM_SILVERWARE, p->conscience);

    printf("\n1. Take the silverware and flee.\n");
    printf("2. Leave it alone and sleep.\n> ");
    int steal = 0;
    scanf("%d", &steal);
    clearBuf();
    printf("\n");

    if (steal == 1) {
        p->conscience -= 25;
        speakText("....Forgive me, old man. I cannot go back to starving.\n\n");
        printf("\a"); fflush(stdout);
        speakText("\"Halt! Where did you steal this silver?!\"\n\n");
        speakText("\"Ah, there you are! I gave you the candlesticks too. Why did you not take them?\"\n\n");
        drawItemFromFile(ITEM_CANDLESTICK, p->conscience);
        speakText("\n\"It is your soul that I am buying for you. I give it to God.\"\n\n");
        checkRebuke(p);
    } else {
        p->conscience += 15;
        speakText("....No. He called me his brother. I will not betray him.\n\n");
        drawItemFromFile(ITEM_CANDLESTICK, p->conscience);
        speakText("\n\"Take these candlesticks for your journey. Walk in the light.\"\n\n");
    }

    // [장면 5] 쁘띠 제르베의 은화 & 어둠 속 3D 수색
    printf("\n[Press Enter]");
    getchar();
    clearScreen();

    guiltEffect(p);

    speakText("Outside Digne, a little boy drops a silver coin.\n");
    speakText("\"Monsieur! My forty-sous coin! Give it back!\"\n");
    speakText("Without thinking, my boot crushes the coin into the dirt...\n");
    speakText("\"Get away!\" I shout. The boy runs away crying.\n\n");
    speakText("....Darkness falls. What have I done?!\n");
    speakText("\"Petit Gervais!! Where are you?!\"\n\n");

    printf("[Press Enter to search in the dark]");
    getchar();

    int found = playSearch3D(p, "Find the silver coin in the dark!",0);
    clearScreen();
    if (found) {
        p->conscience += 25;
        drawItemFromFile(ITEM_COIN, p->conscience);
        speakText("\nI fall to my knees, clutching the silver coin.\n");
        speakText("\"Forgive me... I will become a new man.\"\n\n");
    } else {
        p->conscience -= 20;
        drawItemFromFile(ITEM_COIN, p->conscience);
        speakText("\nI give up searching in the dark...\n\n");
        checkRebuke(p);
    }

    // 1부 1권 종료 후 상태 보정 및 저장
    clampConscience(p);
    p->mission = 2;
    saveGame(p);

    speakText("....End of Book 1. Progress saved.\n");
}
