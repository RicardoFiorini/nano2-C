
#include "editor.h"
#include "buffer.h"
#include "terminal.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>
#include <time.h>

#define EDITOR_TAB_STOP 8

struct editorConfig E;

void initEditor() {
    E.cx = 0;
    E.cy = 0;
    E.rowoff = 0;
    E.coloff = 0;
    E.numrows = 0;
    E.row = NULL;
    E.dirty = 0;

    if (getWindowSize(&E.screenrows, &E.screencols) == -1)
        die("getWindowSize");

    E.screenrows -= 2; // espaço para barra de status e mensagem
    enableRawMode();
}

void cleanupEditor() {
    disableRawMode();
}

void editorScroll() {
    if (E.cy < E.rowoff) {
        E.rowoff = E.cy;
    }
    if (E.cy >= E.rowoff + E.screenrows) {
        E.rowoff = E.cy - E.screenrows + 1;
    }
    if (E.cx < E.coloff) {
        E.coloff = E.cx;
    }
    if (E.cx >= E.coloff + E.screencols) {
        E.coloff = E.cx - E.screencols + 1;
    }
}

void editorDrawRows() {
    for (int y = 0; y < E.screenrows; y++) {
        int filerow = y + E.rowoff;
        if (filerow >= E.numrows) {
            write(STDOUT_FILENO, "~\r\n", 3);
        } else {
            int len = E.row[filerow].size - E.coloff;
            if (len < 0) len = 0;
            if (len > E.screencols) len = E.screencols;
            write(STDOUT_FILENO, &E.row[filerow].chars[E.coloff], len);
            write(STDOUT_FILENO, "\r\n", 2);
        }
    }
}

void editorDrawStatusBar() {
    char status[80], rstatus[80];
    int len = snprintf(status, sizeof(status), "Nano 2.0 - %d linhas %s", E.numrows, E.dirty ? "(modificado)" : "");
    int rlen = snprintf(rstatus, sizeof(rstatus), "%d/%d", E.cy + 1, E.numrows);

    if (len > E.screencols) len = E.screencols;
    write(STDOUT_FILENO, "\x1b[7m", 4);
    write(STDOUT_FILENO, status, len);
    while (len < E.screencols) {
        if (E.screencols - len == rlen) {
            write(STDOUT_FILENO, rstatus, rlen);
            break;
        } else {
            write(STDOUT_FILENO, " ", 1);
            len++;
        }
    }
    write(STDOUT_FILENO, "\x1b[m\r\n", 6);
}

char statusmsg[80];
time_t statusmsg_time;

void editorSetStatusMessage(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(statusmsg, sizeof(statusmsg), fmt, ap);
    va_end(ap);
    statusmsg_time = time(NULL);
}

void editorDrawMessageBar() {
    write(STDOUT_FILENO, "\x1b[K", 3);
    if (time(NULL) - statusmsg_time < STATUS_MSG_TIMEOUT) {
        write(STDOUT_FILENO, statusmsg, strlen(statusmsg));
    }
}

void editorRefreshScreen() {
    editorScroll();
    write(STDOUT_FILENO, "\x1b[?25l", 6); // esconde cursor
    write(STDOUT_FILENO, "\x1b[H", 3);    // move cursor para topo
    editorDrawRows();
    editorDrawStatusBar();
    editorDrawMessageBar();

    char buf[32];
    snprintf(buf, sizeof(buf), "\x1b[%d;%dH", (E.cy - E.rowoff) + 1, (E.cx - E.coloff) + 1);
    write(STDOUT_FILENO, buf, strlen(buf));

    write(STDOUT_FILENO, "\x1b[?25h", 6); // mostra cursor
}

void editorMoveCursor(int key) {
    switch (key) {
        case KEY_ARROW_LEFT:
            if (E.cx != 0) {
                E.cx--;
            } else if (E.cy > 0) {
                E.cy--;
                E.cx = E.row[E.cy].size;
            }
            break;
        case KEY_ARROW_RIGHT:
            if (E.cy < E.numrows) {
                if (E.cx < E.row[E.cy].size) {
                    E.cx++;
                } else if (E.cx == E.row[E.cy].size) {
                    E.cy++;
                    E.cx = 0;
                }
            }
            break;
        case KEY_ARROW_UP:
            if (E.cy != 0) {
                E.cy--;
            }
            break;
        case KEY_ARROW_DOWN:
            if (E.cy < E.numrows) {
                E.cy++;
            }
            break;
    }

    int rowlen = (E.cy >= E.numrows) ? 0 : E.row[E.cy].size;
    if (E.cx > rowlen) {
        E.cx = rowlen;
    }
}

void editorProcessKeypress() {
    int c = editorReadKey();
    switch (c) {
        case CTRL_KEY('q'):
            write(STDOUT_FILENO, "\x1b[2J", 4);
            write(STDOUT_FILENO, "\x1b[H", 3);
            exit(0);
            break;
        case KEY_ARROW_UP:
        case KEY_ARROW_DOWN:
        case KEY_ARROW_LEFT:
        case KEY_ARROW_RIGHT:
            editorMoveCursor(c);
            break;
        case KEY_BACKSPACE:
        case CTRL_KEY('h'):
            editorDelChar();
            break;
        case KEY_DELETE:
            editorMoveCursor(KEY_ARROW_RIGHT);
            editorDelChar();
            break;
        case KEY_ENTER:
            editorInsertRow(E.cy + 1, "", 0);
            E.cy++;
            E.cx = 0;
            break;
        default:
            if (c >= 32 && c <= 126) {
                editorInsertChar(c);
            }
            break;
    }
}

void editorLoop() {
    while (1) {
        editorRefreshScreen();
        editorProcessKeypress();
    }
}
