#ifndef DISPLAY_H
#define DISPLAY_H
#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>
#include "game.h"
#define WIDTH 800
#define HEIGHT 600
#define ATTACK_COLOR (Uint32)0xFF6060FF
#define HEAL_COLOR (Uint32)0x00FF00FF
#define POISON_COLOR (Uint32)0xFF00CFFF
#define BOOST_COLOR (Uint32)0x00FFFFFF
#define BACKGROUND_COLOR (Uint32)0x69c6c9
#define FIGHT_OVER_OVERLAY_COLOR (Uint32)0x80808080
#define BUTTON_COLOR (Uint32)0x828282
#define BUTTON_HOVER_COLOR (Uint32)0xAAAAAA
#define BUTTON_X 75
#define BUTTON_Y 500
#define BUTTON_WIDTH 150
#define BUTTON_HEIGHT 30
#define BUTTON_PADDING 4
#define MSG_X (BUTTON_X + BUTTON_WIDTH * 2 + BUTTON_PADDING * 3 + 20)
#define MSG_Y BUTTON_Y
#define MSG_WIDTH (BUTTON_WIDTH * 2 + BUTTON_PADDING * 3 + 20)
#define MSG_HEIGHT 72
#define MSG_PADDING 6
#define SPRITE_WIDTH 200
#define MENU_X 300
#define MENU_Y 220
#define MENU_WIDTH 200
#define MENU_HEIGHT 40
#define MENU_PADDING 10
#define CHOICE_X 30
#define CHOICE_Y 80
#define CHOICE_WIDTH 240
#define CHOICE_HEIGHT 130
#define CHOICE_PADDING 10
#define END_X 250
#define END_Y 140
#define END_WIDTH 300
#define END_HEIGHT 230
#define END_PADDING 15

typedef enum
{
    MENU,
    MONSTER_CHOICE,
    FIGHT,
    END
} ScreenState;

typedef enum
{
    EASY,
    NORMAL,
    HARD
} AILevel;

// display.c
SDL_Surface *openWindow(char *windowTitle);
void mouseMoved(const SDL_Event *ev);
void drawMenu(SDL_Surface *screen, int ai_level);
int menuClicked(const SDL_Event *ev);
void drawMonsterChoice(SDL_Surface *screen, const Monster *monsters, int count);
int monsterClicked(const SDL_Event *ev, int count);
void drawMonster(SDL_Surface *screen, const Monster *m, int x, int y, int flip, int size);
void drawHealthBar(SDL_Surface *screen, int x, int y, int hp, int max_hp);
void drawButtons(SDL_Surface *screen, const Monster *m, const Game *g);
int buttonClicked(const SDL_Event *ev);
void drawMessages(SDL_Surface *screen, const Game *g);
void drawGame(SDL_Surface *screen, const Game *g);
void drawEndScreen(SDL_Surface *screen, const Game *g);
void resetShownHP();
int canInteract(const Game *g);
#endif
