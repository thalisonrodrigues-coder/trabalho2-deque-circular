#include "visual.h"

static void desenharDigito(SDL_Renderer *ren, int d, int x, int y){
    int segs[10][7] = {
        {1,1,1,1,1,1,0}, {0,1,1,0,0,0,0}, {1,1,0,1,1,0,1}, {1,1,1,1,0,0,1}, {0,1,1,0,0,1,1},
        {1,0,1,1,0,1,1}, {1,0,1,1,1,1,1}, {1,1,1,0,0,0,0}, {1,1,1,1,1,1,1}, {1,1,1,1,0,1,1}
    };
    SDL_Rect r[7] = {
        {x, y, 8, 2}, {x+6, y, 2, 8}, {x+6, y+8, 2, 8},
        {x, y+14, 8, 2}, {x, y+8, 2, 8}, {x, y, 2, 8}, {x, y+7, 8, 2}
    };
    for(int i = 0; i < 7; i++){
        if(segs[d][i]) SDL_RenderFillRect(ren, &r[i]);
    }
}

static void desenharNumero(SDL_Renderer *ren, int num, int x, int y){
    if(num < 0) num = 0;
    if(num > 999) num = 999;

    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    if(num >= 100){
        desenharDigito(ren, (num / 100) % 10, x, y);
        desenharDigito(ren, (num / 10) % 10, x + 11, y);
        desenharDigito(ren, num % 10, x + 22, y);
    }else if(num >= 10){
        desenharDigito(ren, num / 10, x + 5, y);
        desenharDigito(ren, num % 10, x + 16, y);
    }else{
        desenharDigito(ren, num, x + 11, y);
    }
}

static void desenharBotaoMenu(SDL_Renderer *ren, int x, int y, int tecla, int r, int g, int b, int direcao){
    SDL_Rect btn = {x, y, 150, 34};
    SDL_SetRenderDrawColor(ren, 42, 47, 58, 255);
    SDL_RenderFillRect(ren, &btn);

    SDL_SetRenderDrawColor(ren, r, g, b, 255);
    SDL_RenderDrawRect(ren, &btn);

    SDL_Rect badge = {x + 6, y + 6, 22, 22};
    SDL_RenderFillRect(ren, &badge);


    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    desenharDigito(ren, tecla, x + 13, y + 9);


    SDL_SetRenderDrawColor(ren, r, g, b, 255);
    if(direcao == -1){
        SDL_RenderDrawLine(ren, x + 52, y + 17, x + 38, y + 17);
        SDL_RenderDrawLine(ren, x + 38, y + 17, x + 43, y + 12);
        SDL_RenderDrawLine(ren, x + 38, y + 17, x + 43, y + 22);
        SDL_Rect bloco = {x + 56, y + 10, 14, 14};
        SDL_RenderFillRect(ren, &bloco);

    }else if(direcao == 1){
        SDL_Rect bloco = {x + 38, y + 10, 14, 14};
        SDL_RenderFillRect(ren, &bloco);
        SDL_RenderDrawLine(ren, x + 56, y + 17, x + 70, y + 17);
        SDL_RenderDrawLine(ren, x + 70, y + 17, x + 65, y + 12);
        SDL_RenderDrawLine(ren, x + 70, y + 17, x + 65, y + 22);

    }else if(direcao == 2){
        SDL_RenderDrawLine(ren, x + 40, y + 11, x + 52, y + 23);
        SDL_RenderDrawLine(ren, x + 52, y + 11, x + 40, y + 23);

    }else if(direcao == 0){
        SDL_Rect sair = {x + 40, y + 11, 12, 12};
        SDL_RenderDrawRect(ren, &sair);
    }
}

static void desenharCaixaNodo(SDL_Renderer *ren, int x, int y, int valor, int r, int g, int b, int ehInicio, int ehFim){
    SDL_Rect caixa = {x, y, 76, 46};
    SDL_SetRenderDrawColor(ren, r, g, b, 255);
    SDL_RenderFillRect(ren, &caixa);

    SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
    SDL_RenderDrawRect(ren, &caixa);
    SDL_RenderDrawLine(ren, x + 54, y, x + 54, y + 46);

    desenharNumero(ren, valor, x + 8, y + 15);

    if(ehInicio){
        SDL_SetRenderDrawColor(ren, 0, 220, 255, 255);
        SDL_Rect marcIni = {x, y - 10, 34, 5};
        SDL_RenderFillRect(ren, &marcIni);
    }
    if(ehFim){
        SDL_SetRenderDrawColor(ren, 255, 165, 0, 255);
        SDL_Rect marcFim = {x + 42, y + 51, 34, 5};
        SDL_RenderFillRect(ren, &marcFim);
    }
}

void desenharTela(SDL_Renderer *ren, Nodo *inicio, int acao, int passo, int valor, int digitando, const char *textoDigitado){
    SDL_SetRenderDrawColor(ren, 30, 30, 40, 255);
    SDL_RenderClear(ren);


    desenharBotaoMenu(ren, 45, 16, 1, 45, 165, 70, -1);
    desenharBotaoMenu(ren, 215, 16, 2, 45, 165, 70, 1);
    desenharBotaoMenu(ren, 385, 16, 3, 210, 50, 50, 2);
    desenharBotaoMenu(ren, 555, 16, 4, 210, 50, 50, 2);
    desenharBotaoMenu(ren, 725, 16, 0, 160, 165, 175, 0);


    if(digitando){
        SDL_Rect box = {330, 65, 240, 38};
        SDL_SetRenderDrawColor(ren, 45, 50, 65, 255);
        SDL_RenderFillRect(ren, &box);

        SDL_SetRenderDrawColor(ren, 255, 200, 0, 255);
        SDL_RenderDrawRect(ren, &box);

        int valDigitado = 0;
        for(int i = 0; textoDigitado[i] != '\0'; i++){
            if(textoDigitado[i] >= '0' && textoDigitado[i] <= '9'){
                valDigitado = valDigitado * 10 + (textoDigitado[i] - '0');
            }
        }
        desenharNumero(ren, valDigitado, 428, 76);
    }

    int qtd = contar_Nodos(inicio);
    int totalVisual = qtd + ((acao == 1 || acao == 2) ? 1 : 0);
    int passoX = 105;
    int larguraTotal = (totalVisual > 0) ? ((totalVisual - 1) * passoX + 76) : 0;
    int xInicial = (900 - larguraTotal) / 2;
    if(xInicial < 30) xInicial = 30;

    int yBase = 240;
    int x = xInicial;

    if(acao == 1) x += passoX;

    if(inicio != NULL){
        Nodo *atual = inicio;
        int ultimoX = x;
        int idx = 0;

        do{
            int y = yBase;
            int r = 50, g = 110, b = 180;

            if(acao == 3 && atual == inicio){
                r = 210; g = 50; b = 50;
                y -= passo * 3;
            }
            if(acao == 4 && atual->prox == inicio){
                r = 210; g = 50; b = 50;
                y += passo * 3;
            }

            int ehInicio = (idx == 0) ? 1 : 0;
            int ehFim = (atual->prox == inicio) ? 1 : 0;
            desenharCaixaNodo(ren, x, y, atual->chave, r, g, b, ehInicio, ehFim);
            ultimoX = x;

            if(atual->prox != inicio){
                SDL_SetRenderDrawColor(ren, 220, 220, 220, 255);
                SDL_RenderDrawLine(ren, x + 76, y + 23, x + passoX, yBase + 23);
                SDL_RenderDrawLine(ren, x + passoX, yBase + 23, x + passoX - 7, yBase + 18);
                SDL_RenderDrawLine(ren, x + passoX, yBase + 23, x + passoX - 7, yBase + 28);
            }

            x += passoX;
            idx++;
            atual = atual->prox;
        }while(atual != inicio);

        if(acao == 0 && !digitando){
            SDL_SetRenderDrawColor(ren, 255, 200, 0, 255);
            SDL_RenderDrawLine(ren, ultimoX + 65, yBase + 23, ultimoX + 90, yBase + 23);
            SDL_RenderDrawLine(ren, ultimoX + 90, yBase + 23, ultimoX + 90, yBase + 75);
            SDL_RenderDrawLine(ren, ultimoX + 90, yBase + 75, xInicial + 38, yBase + 75);
            SDL_RenderDrawLine(ren, xInicial + 38, yBase + 75, xInicial + 38, yBase + 46);
        }
    }

    if(acao == 1 || acao == 2){
        int destinoX = (acao == 1) ? xInicial : x;
        int destinoY = 115 + (passo * 3);
        desenharCaixaNodo(ren, destinoX, destinoY, valor, 45, 165, 70, (acao == 1), (acao == 2));
    }


    SDL_SetRenderDrawColor(ren, 0, 220, 255, 255);
    SDL_Rect legIni = {210, 455, 18, 6};
    SDL_RenderFillRect(ren, &legIni);

    SDL_SetRenderDrawColor(ren, 255, 165, 0, 255);
    SDL_Rect legFim = {370, 455, 18, 6};
    SDL_RenderFillRect(ren, &legFim);

    SDL_SetRenderDrawColor(ren, 255, 200, 0, 255);
    SDL_Rect legProx = {530, 455, 18, 6};
    SDL_RenderFillRect(ren, &legProx);

    SDL_RenderPresent(ren);
}
