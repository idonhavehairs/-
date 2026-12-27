#include "valjean.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h> // Windows 실시간 키 입력(_getch) 기본 헤더
    #define SLEEP_MS(ms) Sleep(ms)
    void initTerminal(void) { SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), 7); SetConsoleOutputCP(65001); }
    void clearScreen(void) { system("cls"); }
    
    // 엔터 없이 키 하나를 즉시 읽어오는 함수 (Windows)
    static char getKeyInstant(void) {
        return (char)_getch();
    }
#else
    #include <unistd.h>
    #include <termios.h> // Linux 실시간 키 입력 기본 헤더
    #define SLEEP_MS(ms) usleep((ms) * 1000)
    void initTerminal(void) {}
    void clearScreen(void) { system("clear"); }

    // 엔터 없이 키 하나를 즉시 읽어오는 함수 (Linux)
    static char getKeyInstant(void) {
        struct termios oldt, newt;
        char ch;
        tcgetattr(STDIN_FILENO, &oldt);          // 기존 터미널 설정 백업
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);        // 엔터 대기(ICANON) 및 입력 글자 표시(ECHO) 끄기
        tcsetattr(STDIN_FILENO, TCSANOW, &newt); // 즉시 적용
        ch = (char)getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // 원래 터미널 설정으로 복구
        return ch;
    }
#endif

static int isVowel(char c) {
    return (c=='a'||c=='e'||c=='i'||c=='o'||c=='u'||c=='y'||c=='A'||c=='E'||c=='I'||c=='O'||c=='U'||c=='Y');
}

// [한글/영어 겸용] UTF-8 1글자 단위로 깨짐 없이 자연스럽게 출력하는 함수
void speakText(const char *text) {
    int i = 0;
    while (text[i] != '\0') {
        unsigned char c = (unsigned char)text[i];
        int charBytes = 1; // 기본 영어/기호는 1바이트

        // UTF-8 한글(3바이트 문자)인지 판별
        if ((c & 0xE0) == 0xC0) charBytes = 2;
        else if ((c & 0xF0) == 0xE0) charBytes = 3; // 한글은 무조건 여기에 해당!
        else if ((c & 0xF8) == 0xF0) charBytes = 4;

        // 1글자(1~3바이트)를 통째로 화면에 출력 (절대 중간에 찢어지지 않음)
        for (int b = 0; b < charBytes && text[i + b] != '\0'; b++) {
            putchar(text[i + b]);
        }
        fflush(stdout);

        // 호흡 조절 (구두점에서는 쉬고, 한글/영어 글자마다 리듬감 부여)
        if (c == '.' || c == '!' || c == '?') {
            SLEEP_MS(320); // 문장 끝 긴 호흡
        } else if (c == ',' || c == ':') {
            SLEEP_MS(160); // 쉼표 짧은 호흡
        } else if (c == ' ') {
            SLEEP_MS(45);  // 띄어쓰기
        } else if (charBytes == 3) {
            SLEEP_MS(55);  // 한글 1음절(가, 나, 다...) 출력 호흡
        } else {
            SLEEP_MS(25);  // 영어/기타 문자
        }

        i += charBytes; // 다음 글자 위치로 이동
    }
}


void drawItemFromFile(ItemType targetItem, int conscience) {
    FILE *f = fopen("items.txt", "r");
    if (!f) return;

    int id, mat = 0, dot[8][8] = {0}, found = 0;
    while (fscanf(f, "%d %d", &id, &mat) == 2) {
        for (int y = 0; y < 8; y++)
            for (int x = 0; x < 8; x++) fscanf(f, "%d", &dot[y][x]);
        if (id == (int)targetItem) { found = 1; break; }
    }
    fclose(f);
    if (!found) return;

    // RGB 숫자만 저장해 코드 길이 대폭 축소 [4팔레트][4색상]
    const char* rgb[4][4] = {
        {"0", "230;235;240", "130;140;150", "255;220;80"},  // 0: 정상 은
        {"0", "80;80;85",    "40;40;45",    "200;30;30"},   // 1: 타락 은
        {"0", "210;140;60",  "130;75;25",   "245;210;150"}, // 2: 정상 빵
        {"0", "110;115;85",  "65;70;50",    "85;105;75"}    // 3: 상한 빵
    };
    int p = (mat * 2) + (conscience < 40);

    for (int y = 0; y < 8; y += 2) {
        for (int x = 0; x < 8; x++) {
            int t = dot[y][x], b = dot[y+1][x];
            if (!t && !b) printf(" ");
            else if (t == b) printf("\x1b[38;2;%sm█\x1b[0m", rgb[p][t]);
            else if (!t) printf("\x1b[38;2;%sm▄\x1b[0m", rgb[p][b]);
            else if (!b) printf("\x1b[38;2;%sm▀\x1b[0m", rgb[p][t]);
            else printf("\x1b[38;2;%sm\x1b[48;2;%sm▀\x1b[0m", rgb[p][t], rgb[p][b]);
        }
        printf("\n");
    }
}

int playSearch3D(Player *p, const char *goalHint, int chaseMode) {
    int map[8][8] = {
        {1,1,1,1,1,1,1,1}, {1,0,0,0,1,0,0,1}, {1,0,1,0,1,0,1,1}, {1,0,1,0,0,0,0,1},
        {1,0,1,1,1,1,0,1}, {1,0,0,0,0,1,0,1}, {1,1,1,0,0,0,2,1}, {1,1,1,1,1,1,1,1}
    };
    double px = 1.5, py = 1.5, ang = 0.0;
    double jx = 6.5, jy = 1.5;

    clearScreen();

    while (1) {
        int scr[24][40] = {0};
        double maxD = (p->conscience < 40) ? 4.5 : 8.0;

        for (int x = 0; x < 40; x++) {
            double rAng = (ang - 0.52) + (x / 40.0) * 1.04;
            double ex = cos(rAng), ey = sin(rAng), d = 0.0;
            int hit = 0, goal = 0;

            while (!hit && d < maxD) {
                d += 0.05;
                int tx = (int)(px + ex * d), ty = (int)(py + ey * d);
                if (tx < 0 || tx >= 8 || ty < 0 || ty >= 8) { hit = 1; d = maxD; }
                else if (map[ty][tx] == 1) hit = 1;
                else if (map[ty][tx] == 2) { hit = 1; goal = 1; }
            }
            int ceil = (int)(12.0 - 24.0 / d), flr = 24 - ceil;
            int shd = goal ? 6 : (d < maxD*0.3 ? 2 : (d < maxD*0.6 ? 3 : (d < maxD*0.85 ? 4 : 5)));
            for (int y = 0; y < 24; y++) scr[y][x] = (y <= ceil) ? 0 : (y <= flr ? shd : 1);
        }

        const char* pal[7] = {
            "12;12;20", "40;36;32",
            (p->conscience < 40) ? "180;40;40" : "200;205;215",
            (p->conscience < 40) ? "130;30;30" : "140;145;155",
            (p->conscience < 40) ? "80;20;20"  : "85;90;100",
            "30;30;40", "255;220;70"
        };

        // 커서를 맨 위(1,1)로 옮겨 화면 깜빡임 최소화 후 그리기
        printf("\x1b[H");
        for (int y = 0; y < 24; y += 2) {
            for (int x = 0; x < 40; x++) {
                int t = scr[y][x], b = scr[y+1][x];
                if (t == b) printf("\x1b[38;2;%sm█\x1b[0m", pal[t]);
                else printf("\x1b[38;2;%sm\x1b[48;2;%sm▀\x1b[0m", pal[t], pal[b]);
            }
            printf("\n");
        }

        if (map[(int)py][(int)px] == 2) { printf("\a"); fflush(stdout); return 1; }

        if (chaseMode) {
            double distToJavert = hypot(px - jx, py - jy);
            if (distToJavert < 1.1) {
                printf(TR("\a\a\n\"잡았다요놈! 죄수번호24601!\"                 \n","\a\a\n\"I have you now, 24601!\"                    \n"));
                return 0;
            } else if (distToJavert < 3.0) {
                printf(TR("\a[바로 뒤에서 발소리가 들린다]        \n","\a[Footsteps echoing right behind you!]        \n"));
            } else {
                printf("                                             \n");
            }
        }

        printf(TR("\n\"%s\"\n[ W/S : 이동 | A/D : 회전 | Q : 포기하기]        ","\n\"%s\"\n[Hold W/S: Move | A/D: Turn | Q: Quit]        "), goalHint);
        fflush(stdout);

        // 엔터 없이 키를 누르는 즉시 반응!
        char cmd = getKeyInstant();

        if (cmd == 'q' || cmd == 'Q') return 0;
        if (cmd == 'w' || cmd == 'W') { double nx = px+cos(ang)*0.35, ny = py+sin(ang)*0.35; if (map[(int)ny][(int)nx]!=1){px=nx;py=ny;} }
        if (cmd == 's' || cmd == 'S') { double nx = px-cos(ang)*0.35, ny = py-sin(ang)*0.35; if (map[(int)ny][(int)nx]!=1){px=nx;py=ny;} }
        if (cmd == 'a' || cmd == 'A') ang -= 0.22;
        if (cmd == 'd' || cmd == 'D') ang += 0.22;

        if (chaseMode) {
            double jAng = atan2(py - jy, px - jx);
            double njx = jx + cos(jAng) * 0.20;
            double njy = jy + sin(jAng) * 0.20;
            if (map[(int)njy][(int)njx] != 1) { jx = njx; jy = njy; }
        }
    }
}

// ====================================================
// 7가지 핵심 게임 로직 함수
// ====================================================

void saveGame(const Player *p) {
    FILE *f = fopen("save.txt", "w");
    if (f) {
        fprintf(f, "%d %d %d %d", p->conscience, p->location, p->mission, p->ignored);
        fclose(f);
    }
}

void loadGame(Player *p) {
    FILE *f = fopen("save.txt", "r");
    if (f) {
        fscanf(f, "%d %d %d %d", &p->conscience, &p->location, &p->mission, &p->ignored);
        fclose(f);
    }
}

int getDifficulty(const Player *p, int base) {
    return (p->conscience < 40) ? base + 20 : (p->conscience >= 80 ? base - 10 : base);
}

void checkRebuke(Player *p) {
    if (p->conscience < 40) {
        printf("\a");
        fflush(stdout);
        drawItemFromFile(ITEM_CANDLESTICK, p->conscience);
        printf(TR("[은촛대]: ","[Silver candlestick]: "));
        speakText(TR("기억해야한다! 네가 주교와 한 약속을.\n","Remember! your promise to the Bishop!\n"));
        printf(TR("1.떠올린다 2.무시한다\n>","1. Repent (+10 Conscience)  2. Ignore\n> "));
        int c = 0;
        scanf("%d", &c);
        while (getchar() != '\n');
        if (c == 1) p->conscience += 10;
        else p->ignored++;
    }
}

void guiltEffect(const Player *p) {
    if (p->ignored == 1) {
        printf("\a");
        fflush(stdout);
        speakText(TR("...등이 무거운것같다.\n","...Your bag feels heavy.\n"));
    } else if (p->ignored >= 2) {
        speakText(TR("[환청]: 이 강도! 죄수번호 24601! 넌 절대로 숨을수없다!","[HALLUCINATION]: THIEF! 24601! YOU CANNOT HIDE!"));
        printf("\a\n");
        fflush(stdout);
    }
}

void talkNPC(const Player *p, const NPC *n) {
    printf("%s: \"", n->name);
    speakText((p->conscience >= 50) ? n->goodLine : n->badLine);
    printf("\"\n");
}

void showEnding(const Player *p) {
    clearScreen();
    if (p->conscience >= 70 && p->ignored == 0) {
        drawItemFromFile(ITEM_CANDLESTICK, p->conscience);
        printf("[ENDING 1: True Redemption]\n");
    } else if (p->conscience >= 40) {
        drawItemFromFile(ITEM_BREAD, p->conscience);
        printf("[ENDING 2: Quiet Life]\n");
    } else {
        drawItemFromFile(ITEM_CANDLESTICK, p->conscience);
        printf(TR("3번결말: 양심은 어디다 두고 왔니","[ENDING 3: Consumed by Guilt]"));
        for (int i = 0; i < 4; i++) {
            printf("\a");
            fflush(stdout);
            SLEEP_MS(150);
        }
        printf("\n");
    }
}

void clearBuf(void) {
    while (getchar() != '\n');
}

void clampConscience(Player *p) {
    if (p->conscience > 100) p->conscience = 100;
    if (p->conscience < 0) p->conscience = 0;
}
