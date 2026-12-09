#include "display.h"
#include <stdio.h>
static int mouse_x = 0, mouse_y = 0;
static int shown_player_hp = 0, shown_opponent_hp = 0;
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

void resetShownHP()
{
    shown_player_hp = 0;
    shown_opponent_hp = 0;
}

int canInteract(const Game *g)
{
    return shown_opponent_hp == g->opponent.hp && shown_player_hp == g->player.hp;
}

void mouseMoved(const SDL_Event *ev)
{
    if (ev->type != SDL_MOUSEMOTION)
        return;
    mouse_x = ev->motion.x;
    mouse_y = ev->motion.y;
}

void drawMenu(SDL_Surface *screen, AILevel ai_level)
{
    char *levels[3] = {"Facile", "Normal", "Difficile"};
    char labels[3][40];
    sprintf(labels[0], "Jouer");
    sprintf(labels[1], "Difficulte : %s", levels[ai_level]);
    sprintf(labels[2], "Quitter");

    SDL_FillRect(screen, NULL, BACKGROUND_COLOR);
    char *title = "FIGHT OR LEAVE";
    stringRGBA(screen, (WIDTH / 2 - strlen(title) * 4), 150, title, 255, 255, 255, 255);
    for (int i = 0; i < 3; ++i)
    {
        int by = MENU_Y + i * (MENU_HEIGHT + MENU_PADDING);
        Uint32 color = BUTTON_COLOR;
        if (mouse_x >= MENU_X && mouse_x < MENU_X + MENU_WIDTH && mouse_y >= by && mouse_y < by + MENU_HEIGHT)
            color = BUTTON_HOVER_COLOR;
        SDL_Rect button = {.x = MENU_X, .y = by, .w = MENU_WIDTH, .h = MENU_HEIGHT};
        SDL_FillRect(screen, &button, color);
        stringRGBA(screen, (WIDTH / 2 - strlen(labels[i]) * 4), by + MENU_HEIGHT / 2 - 4, labels[i], 255, 255, 255, 255);
    }
}
int menuClicked(const SDL_Event *ev)
{
    if (ev->type != SDL_MOUSEBUTTONUP || ev->button.button != SDL_BUTTON_LEFT)
        return -1;
    for (int i = 0; i < 3; ++i)
    {
        int by = MENU_Y + i * (MENU_HEIGHT + MENU_PADDING);
        if (ev->button.x >= MENU_X && ev->button.x < MENU_X + MENU_WIDTH && ev->button.y >= by && ev->button.y < by + MENU_HEIGHT)
            return i;
    }
    return -1;
}

void drawMonsterChoice(SDL_Surface *screen, const Monster *monsters, int count)
{
    SDL_FillRect(screen, NULL, BACKGROUND_COLOR);
    char *title = "Choisissez votre monstre";
    stringRGBA(screen, (WIDTH / 2 - strlen(title) * 4), 40, title, 255, 255, 255, 255);
    for (int i = 0; i < count; ++i)
    {
        int cx = CHOICE_X + (i % 3) * (CHOICE_WIDTH + CHOICE_PADDING);
        int cy = CHOICE_Y + (i / 3) * (CHOICE_HEIGHT + CHOICE_PADDING);
        Uint32 color = BUTTON_COLOR;
        if (mouse_x >= cx && mouse_x < cx + CHOICE_WIDTH && mouse_y >= cy && mouse_y < cy + CHOICE_HEIGHT)
            color = BUTTON_HOVER_COLOR;
        SDL_Rect cell = {.x = cx, .y = cy, .w = CHOICE_WIDTH, .h = CHOICE_HEIGHT};
        SDL_FillRect(screen, &cell, color);
        drawMonster(screen, &monsters[i], cx + CHOICE_WIDTH / 2 - 50, cy + 5, 0, 50);
        stringRGBA(screen, (cx + CHOICE_WIDTH / 2 - strlen(monsters[i].name) * 4), cy + CHOICE_HEIGHT - 15, monsters[i].name, 255, 255, 255, 255);
    }
}
int monsterClicked(const SDL_Event *ev, int count)
{
    if (ev->type != SDL_MOUSEBUTTONUP || ev->button.button != SDL_BUTTON_LEFT)
        return -1;
    for (int i = 0; i < count; ++i)
    {
        int cx = CHOICE_X + (i % 3) * (CHOICE_WIDTH + CHOICE_PADDING);
        int cy = CHOICE_Y + (i / 3) * (CHOICE_HEIGHT + CHOICE_PADDING);
        if (ev->button.x >= cx && ev->button.x < cx + CHOICE_WIDTH && ev->button.y >= cy && ev->button.y < cy + CHOICE_HEIGHT)
            return i;
    }
    return -1;
}

void drawMonster(SDL_Surface *screen, const Monster *m, int x, int y, int flip, int size)
{
    for (int i = 0; i < m->num_shapes; ++i)
    {
        const Shape *s = &m->shapes[i];
        switch (s->type)
        {
        case 'c':
        {
            int cx = flip ? SPRITE_WIDTH - s->x : s->x;
            filledCircleRGBA(screen, x + cx * size / 100, y + s->y * size / 100, s->a * size / 100, s->red, s->green, s->blue, 255);
            break;
        }

        case 'r':
        {
            int rx = flip ? SPRITE_WIDTH - s->x - s->a : s->x;
            SDL_Rect rect = {.h = s->b * size / 100, .w = s->a * size / 100, .x = x + rx * size / 100, .y = y + s->y * size / 100};
            SDL_FillRect(screen, &rect, SDL_MapRGB(screen->format, s->red, s->green, s->blue));
            break;
        }

        case 'l':
        {
            int x1 = flip ? SPRITE_WIDTH - s->x : s->x;
            int x2 = flip ? SPRITE_WIDTH - s->a : s->a;
            lineRGBA(screen, x + x1 * size / 100, y + s->y * size / 100, x + x2 * size / 100, y + s->b * size / 100, s->red, s->green, s->blue, 255);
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

void drawButtons(SDL_Surface *screen, const Monster *m, const Game *g)
{
    SDL_Rect background = {.x = BUTTON_X, .y = BUTTON_Y, .w = BUTTON_WIDTH * 2 + BUTTON_PADDING * 3, .h = BUTTON_HEIGHT * 2 + BUTTON_PADDING * 3};
    SDL_FillRect(screen, &background, SDL_MapRGB(screen->format, 100, 100, 100));
    for (int i = 0; i < 4; ++i)
    {
        int bx = BUTTON_X + BUTTON_PADDING + (i % 2) * (BUTTON_WIDTH + BUTTON_PADDING);
        int by = BUTTON_Y + BUTTON_PADDING + (i / 2) * (BUTTON_HEIGHT + BUTTON_PADDING);
        SDL_Rect foreground = {.x = bx, .y = by, .w = BUTTON_WIDTH, .h = BUTTON_HEIGHT};
        Uint32 button_color = BUTTON_COLOR;
        if (canInteract(g) && i < m->num_abilities && mouse_x >= bx && mouse_x < bx + BUTTON_WIDTH && mouse_y >= by && mouse_y < by + BUTTON_HEIGHT)
            button_color = BUTTON_HOVER_COLOR;
        SDL_FillRect(screen, &foreground, button_color);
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
    if (shown_opponent_hp > g->opponent.max_hp)
    {
        shown_opponent_hp = g->opponent.hp;
    }
    else if (shown_opponent_hp > g->opponent.hp)
        shown_opponent_hp--;
    else if (shown_opponent_hp < g->opponent.hp)
        shown_opponent_hp++;

    if (shown_player_hp > g->player.max_hp)
    {
        shown_player_hp = g->player.hp;
    }
    else if (shown_player_hp > g->player.hp)
        shown_player_hp--;
    else if (shown_player_hp < g->player.hp)
        shown_player_hp++;
    SDL_FillRect(screen, NULL, BACKGROUND_COLOR);
    drawMonster(screen, &g->opponent, 600, 60, 1, 100);
    stringRGBA(screen, 350, 75, g->opponent.name, 255, 255, 255, 255);
    drawHealthBar(screen, 350, 100, shown_opponent_hp, g->opponent.max_hp);

    drawMonster(screen, &g->player, 40, 250, 0, 100);
    stringRGBA(screen, 300, 375, g->player.name, 255, 255, 255, 255);
    drawHealthBar(screen, 300, 400, shown_player_hp, g->player.max_hp);
    drawMessages(screen, g);
    drawButtons(screen, &g->player, g);
}
void drawEndScreen(SDL_Surface *screen, const Game *g, const Score *scores, int num_scores)
{
    SDL_Surface *ov = SDL_CreateRGBSurface(SDL_HWSURFACE, screen->w, screen->h, 32,
                                           0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    SDL_FillRect(ov, NULL, FIGHT_OVER_OVERLAY_COLOR);

    SDL_BlitSurface(ov, NULL, screen, NULL);
    SDL_FreeSurface(ov);

    SDL_Rect background = {.x = END_X, .y = END_Y, .w = END_WIDTH, .h = END_HEIGHT};
    SDL_FillRect(screen, &background, SDL_MapRGB(screen->format, 50, 50, 50));
    char *fight_over = g->winner == 1 ? "Victoire pour le joueur!" : "Malheureuse defaite";
    stringRGBA(screen, (WIDTH / 2 - strlen(fight_over) * 4), END_Y + END_PADDING, fight_over, 255, 79, 79, 255);

    char line[50];
    sprintf(line, "Nombre de tours : %d", g->turn);
    stringRGBA(screen, END_X + END_PADDING, END_Y + 45, line, 255, 255, 255, 255);
    sprintf(line, "Degats infliges : %d", g->player_damage);
    stringRGBA(screen, END_X + END_PADDING, END_Y + 60, line, 255, 255, 255, 255);
    sprintf(line, "Degats recus    : %d", g->opponent_damage);
    stringRGBA(screen, END_X + END_PADDING, END_Y + 75, line, 255, 255, 255, 255);

    stringRGBA(screen, END_X + END_PADDING, END_Y + 105, "Meilleurs scores :", 255, 255, 255, 255);
    for (int i = 0; i < 5; ++i)
    {
        if (i < num_scores)
            snprintf(line, sizeof(line), "%d. %s - %d tours", i + 1, scores[i].monster_name, scores[i].turns);
        else
            sprintf(line, "%d. ---", i + 1);
        stringRGBA(screen, END_X + END_PADDING, END_Y + 120 + i * 15, line, 255, 255, 255, 255);
    }

    char *back = "Cliquez pour revenir au menu";
    stringRGBA(screen, (WIDTH / 2 - strlen(back) * 4), END_Y + END_HEIGHT - 20, back, 200, 200, 200, 255);
}