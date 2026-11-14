#include <SDL/SDL.h>
#include <SDL/SDL_gfxPrimitives.h>

int main(void)
{
    SDL_Surface *screen = openWindow("Fight or Leave");
    if(!screen){
        return 1;
    }
    int running = 1;
    SDL_Event ev;
    while (running) {
        while (SDL_PollEvent(&ev)) { //empties event stack while checking for a quit event, in the future add keyboard event listening here?
            if (ev.type == SDL_QUIT)
                running = 0;
        }
        SDL_Delay(16); //62.5FPS fine for now broski
    }
    SDL_Quit();
    return 0;
}
