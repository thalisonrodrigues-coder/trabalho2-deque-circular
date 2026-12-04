#ifndef VISUAL_H
#define VISUAL_H

#if defined(_WIN32)
    #include <SDL.h>
#else
    #include <SDL2/SDL.h>
#endif

#include "deque.h"

void desenharTela(SDL_Renderer *ren, Nodo *inicio, int acao, int passo, int valor, int digitando, const char *textoDigitado);

#endif
