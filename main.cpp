#define SDL_MAIN_USE_CALLBACKS 1
#include<SDL3/SDL.h>
#include<SDL3/SDL_main.h>
#include <fstream>
#include <vector>

SDL_Window *win = NULL;
SDL_Renderer *render = NULL;

bool debug = true;

const int w = 1920;
const int h = 1080;

int trangle = 0;

std::vector<int> buff;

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
                buff.push_back(STL.get());
            }
        }
        STL.close();
    }
    if(debug)
    {
        for(int i = 0; i < buff.size(); i++)
        {
            SDL_Log("bin[%i]: %i", i, buff[i]);
        }
    
    }

    trangle = buff[80] + buff[81] + buff[82] + buff[83];

    for(int i = 84; i < buff.size(); i+=2)
    {
        if((buff[i] << 1)>=256){buff[i+1] = (buff[i+1]<<1)+1;if(buff[i+1] >= 256){buff[i+1] -= 256;}buff[i] -= 128;}
        if(debug){SDL_Log("bin[%i]: %i", i+1, buff[i+1]);}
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
    if(debug)
    {
        SDL_Log("argc: %i", argc);
        SDL_Log("argv: %s", argv[0]);
        SDL_Log("bin size: %i", buff.size());
    }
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