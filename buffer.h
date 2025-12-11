#ifndef BUFFER_H
#define BUFFER_H

// Estrutura de linha
typedef struct erow {
    int size;
    char *chars;
    char *render;
} erow;

// Configuração global do editor
struct editorConfig {
    int cx, cy;          // Posição do cursor
    int rowoff;          // Scroll vertical
    int coloff;          // Scroll horizontal
    int screenrows;
    int screencols;
    int numrows;         // Total de linhas
    erow *row;           // Lista de linhas
    int dirty;           // Alterações não salvas
};

extern struct editorConfig E;

// Funções de manipulação de buffer
void editorInsertRow(int at, const char *s, size_t len);
void editorDelRow(int at);
void editorRowInsertChar(erow *row, int at, int c);
void editorRowDelChar(erow *row, int at);
void editorInsertChar(int c);
void editorDelChar();
void editorRowAppendString(erow *row, const char *s, size_t len);
void editorUpdateRow(erow *row);

void editorOpen(const char *filename);
void editorSave(const char *filename);
char *editorRowsToString(int *buflen);

#endif
