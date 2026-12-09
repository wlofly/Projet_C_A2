#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>
#include <stdlib.h>
#include <time.h>
#include "display.h"
#include "game.h"

int main(void)
{
    SDL_Surface *screen = openWindow("Fight or Leave");
    if (!screen)
    {
        return 1;
    }
    srand(time(NULL));
    int running = 1;
    ScreenState current_screen = MENU;
    AILevel ai_level = NORMAL;
    SDL_Event ev;
    Game game;
    int count = 0;
    Monster *monsters = load_all_monsters("./data/list.txt", &count);
    Monster player;
    Monster opponent;
    Score *scores = NULL;
    int num_scores = 0;
    while (running)
    {
        while (SDL_PollEvent(&ev))
        {
            mouseMoved(&ev);
            switch (current_screen)
            {
            case MENU:
            {
                int button = menuClicked(&ev);
                if (button == 0)
                    current_screen = MONSTER_CHOICE;
                else if (button == 1)
                    ai_level = (ai_level + 1) % 3;
                else if (button == 2)
                    running = 0;
                break;
            }
            case MONSTER_CHOICE:
            {
                int choice = monsterClicked(&ev, count);
                if (choice != -1)
                {
                    int other = rand() % count;
                    if (other == choice && count > 1)
                        other = (other + 1) % count;
                    player = monsters[choice];
                    opponent = monsters[other];
                    new_game(&game, &player, &opponent);
                    game.ai_level = ai_level;
                    current_screen = FIGHT;
                    resetShownHP();
                }
                break;
            }
            case FIGHT:
            {
                int button = buttonClicked(&ev);
                if (button != -1 && canInteract(&game))
                {
                    play_turn(&game, button);
                }
                break;
            }
            case END:
                if (ev.type == SDL_MOUSEBUTTONUP && ev.button.button == SDL_BUTTON_LEFT)
                    current_screen = MENU;
                break;
            }
            if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE && current_screen == MONSTER_CHOICE)
                current_screen = MENU;

            if (ev.type == SDL_KEYDOWN && current_screen >= FIGHT)
            {
                if (ev.key.keysym.sym == SDLK_ESCAPE)
                {
                    current_screen = MENU;
                }
                if (ev.key.keysym.sym >= SDLK_1 && ev.key.keysym.sym <= SDLK_3)
                {
                    int slot = ev.key.keysym.sym - SDLK_1 + 1;
                    if (ev.key.keysym.mod == KMOD_LSHIFT)
                    {
                        if (save_game_slot(&game, slot))
                            add_message(&game, "Partie sauvegardee");
                    }
                    else if (load_game_slot(&game, slot))
                        add_message(&game, "Partie chargee");
                }
                else if (ev.key.keysym.sym == SDLK_n)
                {
                    new_game(&game, &player, &opponent);
                    game.ai_level = ai_level;
                }
            }

            if (ev.type == SDL_QUIT)
                running = 0;
        }
        if (current_screen == FIGHT && game.finished)
        {
            if (game.winner == 1)
                append_score(game.player.name, game.turn);
            free(scores);
            scores = load_sorted_scores(SCORES_FILE, &num_scores);
        }
        if (current_screen >= FIGHT)
            current_screen = game.finished ? END : FIGHT;

        switch (current_screen)
        {
        case MENU:
            drawMenu(screen, ai_level);
            break;
        case MONSTER_CHOICE:
            drawMonsterChoice(screen, monsters, count);
            break;
        case FIGHT:
            drawGame(screen, &game);
            break;
        case END:
            drawGame(screen, &game);
            drawEndScreen(screen, &game, scores, num_scores);
            break;
        }
        SDL_UpdateRect(screen, 0, 0, 0, 0);
        SDL_Delay(16); // 62.5FPS fine for now broski
    }
    free(monsters);
    free(scores);
    SDL_Quit();
    return 0;
}
