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

void drawMonster(SDL_Surface *screen, const Monster *m, int x, int y)
{
    for (int i = 0; i < m->num_shapes; ++i)
    {
        const Shape *s = &m->shapes[i];
        switch (s->type)
        {
        case 'c':

            filledCircleRGBA(screen, x + s->x, y + s->y, s->a, s->red, s->green, s->blue, 255);
            break;

        case 'r':
            SDL_Rect rect = {.h = s->b, .w = s->a, .x = x + s->x, .y = y + s->y};
            SDL_FillRect(screen, &rect, SDL_MapRGB(screen->format, s->red, s->green, s->blue));
            break;

        case 'l':
            lineRGBA(screen, x + s->x, y + s->y, x + s->a, y + s->b, s->red, s->green, s->blue, 255);
            break;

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
            sprintf(abilityString, "%s %d", m->abilities[i].name, m->abilities[i].power);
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
    drawMonster(screen, &g->opponent, 600, 60);
    stringRGBA(screen, 350, 75, g->opponent.name, 255, 255, 255, 255);
    drawHealthBar(screen, 350, 100, g->opponent.hp, g->opponent.max_hp);

    drawMonster(screen, &g->player, 40, 250);
    stringRGBA(screen, 300, 375, g->player.name, 255, 255, 255, 255);
    drawHealthBar(screen, 300, 400, g->player.hp, g->player.max_hp);
    drawMessages(screen, g);
    drawButtons(screen, &g->player);
}
void drawEndScreen(SDL_Surface *screen, const Game *g)
{
    (void)screen;
    (void)g;
}