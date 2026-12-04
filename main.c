#if defined(_WIN32)
    #include <SDL.h>
#else
    #include <SDL2/SDL.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "deque.h"
#include "visual.h"

int main(void){
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *janela = SDL_CreateWindow("Deque Circular - [1]Ins.Ini [2]Ins.Fim [3]Rem.Ini [4]Rem.Fim [0]Sair",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 900, 500, SDL_WINDOW_SHOWN);
    SDL_Renderer *ren = SDL_CreateRenderer(janela, -1, SDL_RENDERER_ACCELERATED);

    Nodo *lista = NULL;
    lista = insercao_Inicio(lista, 67);
    lista = insercao_Fim(lista, 42);
    lista = insercao_Fim(lista, 777);

    imprimir(lista);

    int acao = 0, passo = 0, valor = 0, rodando = 1;
    int digitando = 0;
    char texto[16] = "";
    SDL_Event ev;

    while(rodando){
        while(SDL_PollEvent(&ev)){
            if(ev.type == SDL_QUIT){
                rodando = 0;
            }else if(digitando != 0){
                if(ev.type == SDL_TEXTINPUT){
                    if(ev.text.text[0] >= '0' && ev.text.text[0] <= '9' && strlen(texto) < 3){
                        strcat(texto, ev.text.text);
                    }
                }else if(ev.type == SDL_KEYDOWN){
                    int k = ev.key.keysym.sym;
                    if(k == SDLK_BACKSPACE && strlen(texto) > 0){
                        texto[strlen(texto) - 1] = '\0';
                    }else if(k == SDLK_RETURN || k == SDLK_KP_ENTER){
                        if(strlen(texto) > 0){
                            valor = atoi(texto);
                            acao = digitando;
                            passo = 0;
                        }
                        digitando = 0;
                        texto[0] = '\0';
                        SDL_StopTextInput();
                    }else if(k == SDLK_ESCAPE){
                        digitando = 0;
                        texto[0] = '\0';
                        SDL_StopTextInput();
                    }
                }
            }else if(acao == 0 && ev.type == SDL_KEYDOWN){
                int k = ev.key.keysym.sym;
                if(k == SDLK_0 || k == SDLK_ESCAPE){
                    rodando = 0;
                }else if((k == SDLK_1 || k == SDLK_2) && contar_Nodos(lista) < 8){
                    digitando = (k == SDLK_1) ? 1 : 2;
                    texto[0] = '\0';
                    SDL_StartTextInput();
                }else if(k == SDLK_3 && lista != NULL){
                    acao = 3;
                    passo = 0;
                }else if(k == SDLK_4 && lista != NULL){
                    acao = 4;
                    passo = 0;
                }
            }
        }

        if(acao != 0){
            passo++;
            if(passo >= 45){
                if(acao == 1) lista = insercao_Inicio(lista, valor);
                if(acao == 2) lista = insercao_Fim(lista, valor);
                if(acao == 3) lista = remocao_Inicio(lista);
                if(acao == 4) lista = remocao_Fim(lista);

                printf("Quantidade de nodos: %d | ", contar_Nodos(lista));
                imprimir(lista);
                acao = 0;
                passo = 0;
            }
        }

        desenharTela(ren, lista, acao, passo, valor, digitando, texto);
        SDL_Delay(16);
    }

    if(digitando != 0) SDL_StopTextInput();
    liberar(lista);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}
