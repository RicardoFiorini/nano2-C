#ifndef TERMINAL_H
#define TERMINAL_H

// -------------------------------------------
// Códigos de teclas especiais (> 255)
// -------------------------------------------
enum EditorKey {
    KEY_NULL = 0,        // Nenhuma tecla
    KEY_CTRL_C = 3,
    KEY_CTRL_D = 4,
    KEY_CTRL_H = 8,
    KEY_TAB = 9,
    KEY_ENTER = 13,
    KEY_ESC = 27,
    KEY_BACKSPACE = 127,

    // Teclas de controle extendidas (a partir de 1000)
    KEY_ARROW_LEFT = 1000,
    KEY_ARROW_RIGHT,
    KEY_ARROW_UP,
    KEY_ARROW_DOWN,
    KEY_DELETE,
    KEY_HOME,
    KEY_END,
    KEY_PAGE_UP,
    KEY_PAGE_DOWN
};

// -------------------------------------------
// Funções de controle do terminal
// -------------------------------------------

// Ativa o modo raw (sem buffering, sem eco, leitura byte a byte)
void enableRawMode();

// Restaura configurações padrão do terminal
void disableRawMode();

// Lida com falhas fatais e exibe erro
void die(const char *s);

// Lê uma tecla (com suporte a sequências de escape)
int editorReadKey();

// Obtém posição atual do cursor (via escape sequence)
int getCursorPosition(int *rows, int *cols);

// Obtém tamanho da tela (fallback para getCursorPosition se ioctl falhar)
int getWindowSize(int *rows, int *cols);

#endif
