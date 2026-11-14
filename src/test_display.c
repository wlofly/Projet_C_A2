#include "display.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    SDL_Surface *screen = openWindow("Fight or leave - Test");
    if (!screen)
    {
        return 1;
    }
    int running = 1;
    SDL_Event ev;

    Monster test_player = {.name = "Joueur test", .hp = 80, .max_hp = 100, .atk = 12, .def = 6, .speed = 8, .num_abilities = 4, .num_shapes = 7};
    test_player.shapes[0] = (Shape){'r', 70, 100, 60, 70, 0, 90, 200};
    test_player.shapes[1] = (Shape){'c', 100, 75, 28, 0, 240, 200, 160};
    test_player.shapes[2] = (Shape){'c', 92, 70, 4, 0, 0, 0, 0};
    test_player.shapes[3] = (Shape){'c', 108, 70, 4, 0, 0, 0, 0};
    test_player.shapes[4] = (Shape){'l', 130, 110, 170, 60, 200, 200, 200};
    test_player.shapes[5] = (Shape){'r', 75, 170, 15, 30, 0, 50, 120};
    test_player.shapes[6] = (Shape){'r', 110, 170, 15, 30, 0, 50, 120};
    test_player.abilities[0] = (Ability){"Attaque", 15, ATTACK};
    test_player.abilities[1] = (Ability){"Soin", 10, HEAL};
    test_player.abilities[2] = (Ability){"Poison", 8, POISON};
    test_player.abilities[3] = (Ability){"Renfort", 5, BOOST};

    Monster test_monster = {.name = "Faux adversaire", .hp = 25, .max_hp = 30, .atk = 13, .def = 4, .speed = 5, .num_abilities = 3, .num_shapes = 4};
    test_monster.shapes[0] = (Shape){'r', 55, 95, 90, 70, 150, 30, 30};
    test_monster.shapes[1] = (Shape){'c', 100, 70, 32, 0, 190, 45, 40};
    test_monster.shapes[2] = (Shape){'c', 88, 62, 5, 0, 255, 230, 0};
    test_monster.shapes[3] = (Shape){'l', 60, 140, 20, 175, 150, 30, 30};
    test_monster.abilities[0] = (Ability){"Attaque", 12, ATTACK};
    test_monster.abilities[1] = (Ability){"Soin", 5, HEAL};
    test_monster.abilities[2] = (Ability){"Poison", 17, POISON};

    Game g = {};
    g.player = test_player;
    g.opponent = test_monster;
    strcpy(g.messages[0], "Message de test 1");
    strcpy(g.messages[1], "Faux adversaire utilise Soin : +5 PV");
    strcpy(g.messages[2], "Joueur test est empoisonne");
    strcpy(g.messages[3], "Faux adversaire utilise Attaque : 12 degats");
    strcpy(g.messages[4], "Le combat commence !");
    drawGame(screen, &g);
    while (running)
    {
        SDL_UpdateRect(screen, 0, 0, 0, 0);
        while (SDL_PollEvent(&ev))
        {
            if (ev.type == SDL_QUIT)
                running = 0;
            int button = buttonClicked(&ev);
            if (button != -1)
                printf("bouton %d\n", button);
        }
        SDL_Delay(16); // 62.5FPS fine for now broski
    }
    SDL_Quit();
    return 0;
}
