#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>
#include "display.h"
#include "game.h"

int main(void)
{
    SDL_Surface *screen = openWindow("Fight or Leave");
    if (!screen)
    {
        return 1;
    }
    int running = 1;
    SDL_Event ev;
    Game game;
    int count = 0;
    Monster *monsters = load_all_monsters("./data/list.txt", &count);
    Monster player = monsters[1];
    Monster opponent = monsters[0];
    new_game(&game, &player, &opponent);
    while (running)
    {
        while (SDL_PollEvent(&ev))
        {
            if (!game.finished)
            {
                int button = buttonClicked(&ev);
                if (button != -1)
                {
                    play_turn(&game, button);
                }
            }
            if (ev.type == SDL_KEYDOWN)
            {
                if (ev.key.keysym.sym == SDLK_s)
                {
                    save_game(&game, "game.save");
                    add_message(&game, "Partie sauvegardee");
                }
                else if (ev.key.keysym.sym == SDLK_l)
                {
                    load_game(&game, "game.save");
                    add_message(&game, "Partie chargee");
                }
                else if (ev.key.keysym.sym == SDLK_n)
                {
                    new_game(&game, &player, &opponent);
                }
            }

            if (ev.type == SDL_QUIT)
                running = 0;
        }
        drawGame(screen, &game);
        SDL_UpdateRect(screen, 0, 0, 0, 0);
        SDL_Delay(16); // 62.5FPS fine for now broski
    }
    SDL_Quit();
    return 0;
}
