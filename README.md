# Deque Circular com Simulação Visual em SDL2

Implementação modular em **linguagem C** de um **Deque Circular** com alocação dinâmica de memória (`malloc` / `free`) e visualização animada utilizando **SDL2**.

## Estrutura do Projeto
- `deque.h` / `deque.c`: estrutura `Nodo` e operações de deque circular (`insercao_Inicio`, `insercao_Fim`, `remocao_Inicio`, `remocao_Fim`, `liberar`, `imprimir`, `contar_Nodos`).
- `visual.h` / `visual.c`: renderização gráfica em SDL2, animação das operações, marcadores visuais e menu de teclas.
- `main.c`: loop principal, captura de eventos/teclado (`SDL_TEXTINPUT` e teclas de comando) e integração lógica/visual.
- `trabalho_dois.cbp`: projeto configurado no Code::Blocks.

## Controles na Janela Gráfica
- **`1`**: Inserir elemento no **início** (digita o valor e pressiona `Enter`).
- **`2`**: Inserir elemento no **fim** (digita o valor e pressiona `Enter`).
- **`3`**: Remover elemento do **início**.
- **`4`**: Remover elemento do **fim**.
- **`0`** ou **`ESC`**: Encerrar e liberar a memória dinamicamente alocada.

## Compilação e Execução

### Linux (GCC / Code::Blocks)
Com `libsdl2-dev` instalado:
```bash
gcc -Wall -Wextra main.c deque.c visual.c -o trabalho_dois -lSDL2
./trabalho_dois
```

### Windows (MinGW / SDL2 + `SDL2.dll`)
1. Baixe e extraia o pacote de desenvolvimento SDL2 correspondente ao seu compilador MinGW (32 bits x86 ou 64 bits x64).
2. Configure os diretórios de **include** (`.../include/SDL2` ou `.../include`) e de **lib** (`.../lib/x86` ou `.../lib/x64`) no projeto/IDE (como Code::Blocks ou VS Code).
3. Adicione as *flags* de ligação na ordem correta:
   ```text
   -lmingw32 -lSDL2main -lSDL2
   ```
4. Copie o arquivo `SDL2.dll` correspondente para a mesma pasta do executável gerado (`trabalho_dois.exe`).
