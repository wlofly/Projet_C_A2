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

// display.c
SDL_Surface *openWindow(char *windowTitle);
void drawMonster(SDL_Surface *screen, const Monster *m, int x, int y, int flip);
void drawHealthBar(SDL_Surface *screen, int x, int y, int hp, int max_hp);
void drawButtons(SDL_Surface *screen, const Monster *m);
int buttonClicked(const SDL_Event *ev);
void drawMessages(SDL_Surface *screen, const Game *g);
void drawGame(SDL_Surface *screen, const Game *g);
void drawEndScreen(SDL_Surface *screen, const Game *g);
#endif
