#include "display.h"
#include <stdio.h>
SDL_Surface *openWindow(char *windowTitle)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        fprintf(stderr, "SDL Init Error: %s\n", SDL_GetError());
        return NULL;
    }
    SDL_Surface *s = SDL_SetVideoMode(WIDTH, HEIGHT, 32, SDL_HWSURFACE);
    if (!s)
    {
        fprintf(stderr, "SDL SetVideoMode Error: %s\n", SDL_GetError());
        SDL_Quit();
        return NULL;
    }
    SDL_WM_SetCaption(windowTitle, NULL);
    return s;
}

void drawMonster(SDL_Surface *screen, const Monster *m, int x, int y, int flip)
{
    for (int i = 0; i < m->num_shapes; ++i)
    {
        const Shape *s = &m->shapes[i];
        switch (s->type)
        {
        case 'c':
        {
            int cx = flip ? SPRITE_WIDTH - s->x : s->x;
            filledCircleRGBA(screen, x + cx, y + s->y, s->a, s->red, s->green, s->blue, 255);
            break;
        }

        case 'r':
        {
            int rx = flip ? SPRITE_WIDTH - s->x - s->a : s->x;
            SDL_Rect rect = {.h = s->b, .w = s->a, .x = x + rx, .y = y + s->y};
            SDL_FillRect(screen, &rect, SDL_MapRGB(screen->format, s->red, s->green, s->blue));
            break;
        }

        case 'l':
        {
            int x1 = flip ? SPRITE_WIDTH - s->x : s->x;
            int x2 = flip ? SPRITE_WIDTH - s->a : s->a;
            lineRGBA(screen, x + x1, y + s->y, x + x2, y + s->b, s->red, s->green, s->blue, 255);
            break;
        }

        default:
            break;
        }
    }
}

void drawHealthBar(SDL_Surface *screen, int x, int y, int hp, int max_hp)
{
    SDL_Rect background = {.x = x, .y = y, .w = 200, .h = 20};
    SDL_FillRect(screen, &background, SDL_MapRGB(screen->format, 130, 130, 130));
    SDL_Rect foreground = {.x = x + 4, .y = y + 4, .w = (int)((double)hp / max_hp * 192), .h = 12};
    SDL_FillRect(screen, &foreground, SDL_MapRGB(screen->format, (hp < max_hp / 5 ? 255 : (hp < max_hp / 2 ? 255 : 0)), (hp > max_hp / 2 ? 255 : (hp > max_hp / 5 ? 255 : 0)), 0));
    char hps[20];
    sprintf(hps, "%d/%d", hp, max_hp);
    stringRGBA(screen, x, y - 10, hps, 255, 255, 255, 255);
}

void drawButtons(SDL_Surface *screen, const Monster *m)
{
    SDL_Rect background = {.x = BUTTON_X, .y = BUTTON_Y, .w = BUTTON_WIDTH * 2 + BUTTON_PADDING * 3, .h = BUTTON_HEIGHT * 2 + BUTTON_PADDING * 3};
    SDL_FillRect(screen, &background, SDL_MapRGB(screen->format, 100, 100, 100));
    for (int i = 0; i < 4; ++i)
    {
        int bx = BUTTON_X + BUTTON_PADDING + (i % 2) * (BUTTON_WIDTH + BUTTON_PADDING);
        int by = BUTTON_Y + BUTTON_PADDING + (i / 2) * (BUTTON_HEIGHT + BUTTON_PADDING);
        SDL_Rect foreground = {.x = bx, .y = by, .w = BUTTON_WIDTH, .h = BUTTON_HEIGHT};
        SDL_FillRect(screen, &foreground, SDL_MapRGB(screen->format, 130, 130, 130));
        if (i < m->num_abilities)
        {
            Uint32 color;
            switch (m->abilities[i].effect)
            {
            case ATTACK:
                color = ATTACK_COLOR;
                break;
            case HEAL:
                color = HEAL_COLOR;
                break;
            case POISON:
                color = POISON_COLOR;
                break;
            case BOOST:
                color = BOOST_COLOR;
                break;
            default:
                color = SDL_MapRGB(screen->format, 255, 255, 255);
                break;
            }
            char abilityString[50];
            sprintf(abilityString, "%s", m->abilities[i].name);
            stringColor(screen, bx + 10, by + 10, abilityString, color);
        }
    }
}
int buttonClicked(const SDL_Event *ev)
{
    if (ev->type != SDL_MOUSEBUTTONUP || ev->button.button != SDL_BUTTON_LEFT)
        return -1;
    for (int i = 0; i < 4; ++i)
    {
        // same position calculation as drawButtons
        int bx = BUTTON_X + BUTTON_PADDING + (i % 2) * (BUTTON_WIDTH + BUTTON_PADDING);
        int by = BUTTON_Y + BUTTON_PADDING + (i / 2) * (BUTTON_HEIGHT + BUTTON_PADDING);
        if (ev->button.x >= bx && ev->button.x < bx + BUTTON_WIDTH && ev->button.y >= by && ev->button.y < by + BUTTON_HEIGHT)
            return i;
    }
    return -1;
}
void drawMessages(SDL_Surface *screen, const Game *g)
{
    SDL_Rect background = {.x = MSG_X, .y = MSG_Y, .w = MSG_WIDTH, .h = MSG_HEIGHT};
    SDL_FillRect(screen, &background, SDL_MapRGB(screen->format, 255, 255, 255));
    for (int i = 0; i < NUM_MESSAGES; ++i)
    {
        char line[(MSG_WIDTH - MSG_PADDING * 2) / 8];
        sprintf(line, "%.*s", (int)sizeof(line) - 1, g->messages[i]);
        stringRGBA(screen, MSG_X + MSG_PADDING, MSG_Y + MSG_PADDING + i * 13, line, 0, 0, 0, 255);
    }
}
void drawGame(SDL_Surface *screen, const Game *g)
{
    SDL_FillRect(screen, NULL, BACKGROUND_COLOR);
    drawMonster(screen, &g->opponent, 600, 60, 1);
    stringRGBA(screen, 350, 75, g->opponent.name, 255, 255, 255, 255);
    drawHealthBar(screen, 350, 100, g->opponent.hp, g->opponent.max_hp);

    drawMonster(screen, &g->player, 40, 250, 0);
    stringRGBA(screen, 300, 375, g->player.name, 255, 255, 255, 255);
    drawHealthBar(screen, 300, 400, g->player.hp, g->player.max_hp);
    drawMessages(screen, g);
    drawButtons(screen, &g->player);
    if (g->finished)
    {
        SDL_Surface *ov = SDL_CreateRGBSurface(SDL_HWSURFACE, screen->w, screen->h, 32,
                                               0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
        SDL_FillRect(ov, NULL, FIGHT_OVER_OVERLAY_COLOR);

        SDL_BlitSurface(ov, NULL, screen, NULL);
        char *fight_over = g->winner == 1 ? "Victoire pour le joueur!" : "Malheureuse defaite";
        stringRGBA(screen, (WIDTH / 2 - strlen(fight_over) * 4), HEIGHT / 2 + 4, fight_over, 255, 79, 79, 255);
    }
}
void drawEndScreen(SDL_Surface *screen, const Game *g)
{
    (void)screen;
    (void)g;
}