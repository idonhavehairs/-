#ifndef VALJEAN_H
#define VALJEAN_H

// [valjean.h 상단에 추가]
extern int g_lang; // 0: 한국어(Korean), 1: 영어(English)

// 현재 언어 설정(g_lang)에 따라 한국어 또는 영어를 자동으로 선택하는 매크로
#define TR(ko, en) ((g_lang == 0) ? (ko) : (en))


typedef enum { ITEM_SILVERWARE = 0, ITEM_CANDLESTICK = 1, ITEM_BREAD = 2, ITEM_COIN = 3 } ItemType;
typedef enum { MAT_SILVER = 0, MAT_BREAD = 1 } MaterialType;

typedef struct {
    int conscience; // 비공개 양심 (0~100)
    int location;
    int mission;
    int ignored;    // 경고 무시 횟수
} Player;

typedef struct {
    char name[20];
    char goodLine[100];
    char badLine[100];
} NPC;

void initTerminal(void);
void clearScreen(void);
void speakText(const char *text);
void drawItemFromFile(ItemType item, int conscience);
int playSearch3D(Player *p, const char *goalHint, int chaseMode);
void saveGame(const Player *p);
void loadGame(Player *p);
int getDifficulty(const Player *p, int base);
void checkRebuke(Player *p);
void guiltEffect(const Player *p);
void talkNPC(const Player *p, const NPC *n);
void showEnding(const Player *p);
// 공통 보조 유틸리티 함수
void clearBuf(void);
void clampConscience(Player *p);


#endif
