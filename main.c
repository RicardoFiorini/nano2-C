#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#include "editor.h"
#include "buffer.h"
#include "terminal.h"

int main(int argc, char *argv[]) {
    // Suporte a UTF-8 no Linux/macOS
    setlocale(LC_ALL, "");

    // Inicializa estado interno do editor
    initEditor();

    // Mensagem inicial
    editorSetStatusMessage("CTRL+Q para sair | Nano 2.0");

    // Se foi passado um nome de arquivo, abrir
    if (argc >= 2) {
        editorOpen(argv[1]);
    }

    // Loop principal
    editorLoop();

    return 0;
}
