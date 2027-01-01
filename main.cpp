#define SDL_MAIN_USE_CALLBACKS 1
#include<SDL3/SDL.h>
#include<SDL3/SDL_main.h>
#include <fstream>
#include <vector>

SDL_Window *win = NULL;
SDL_Renderer *render = NULL;

const int w = 1920;
const int h = 1080;

std::vector<int> bin;

std::ifstream STL;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv)
{
    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Error init SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if(argc > 2)
    {
        SDL_Log("Too many arguments: %i", argc);
        return SDL_APP_FAILURE;
    }
    else if(argc == 1)
    {
        SDL_Log("No arguments: %i", argc);
        return SDL_APP_FAILURE;
    }
    else
    {
        STL.open(argv[1], std::ios::binary);
        if(STL.good() != true)
        {
            SDL_Log("Error loading file: %s", strerror(errno));
            STL.close();
            return SDL_APP_FAILURE;
        }
        while(!STL.eof())
        {
            for(int i = 0; i < 4; i++)
            {
                bin.push_back(STL.get());
            }
            STL.get();
        }
        //SDL_Log("%i", bin[0]);
    }
    win = SDL_CreateWindow("3DViewer", w, h, SDL_WINDOW_RESIZABLE);
    if(win == NULL)
    {
        SDL_Log("Error creating window: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    render = SDL_CreateRenderer(win, NULL);
    if(render == NULL)
    {
        SDL_Log("Error creating renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_Log("argc: %i", argc);
    SDL_Log("argv: %s", argv[0]);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *ev)
{
    if(ev->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_SetRenderDrawColor(render, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(render);
    SDL_RenderPresent(render);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{

}