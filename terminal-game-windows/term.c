#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "term.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifdef _WIN32
  #include <windows.h>
  #include <conio.h>
#else
  #include <termios.h>
  #include <unistd.h>
  #include <sys/ioctl.h>
  #include <time.h>
#endif

void term_init(void){
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);                       // curly quotes, dashes, accents
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if(GetConsoleMode(h, &mode)){
        SetConsoleMode(h, mode | 0x0004);              // ENABLE_VIRTUAL_TERMINAL_PROCESSING (colors)
    }
#endif
}

void term_cleanup(void){
    term_reset();
    printf("\n");
    fflush(stdout);
}

void term_clear(void){
    fputs("\033[2J\033[H", stdout);
}

void term_sleep(int ms){
    fflush(stdout);
#ifdef _WIN32
    Sleep(ms);
#else
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
    nanosleep(&ts, NULL);
#endif
}

int term_width(void){
    int w = 80;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    if(GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info)){
        w = info.srWindow.Right - info.srWindow.Left + 1;
    }
#else
    struct winsize ws;
    if(ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0) w = ws.ws_col;
#endif
    return w < 20 ? 20 : w;
}

int term_height(void){
    int h = 24;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    if(GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info)){
        h = info.srWindow.Bottom - info.srWindow.Top + 1;
    }
#else
    struct winsize ws;
    if(ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_row > 0) h = ws.ws_row;
#endif
    return h < 10 ? 10 : h;
}

int term_getkey(void){
    fflush(stdout);
#ifdef _WIN32
    int c = _getch();
    if(c == 0 || c == 0xE0){ _getch(); return 0; }     // arrow or function key: ignore it
    if(c == 3) { fputs("\n", stdout); exit(0); }       // Ctrl+C
    return c;
#else
    struct termios old, raw;
    int is_tty = isatty(STDIN_FILENO);
    if(is_tty){
        tcgetattr(STDIN_FILENO, &old);
        raw = old;
        raw.c_lflag &= ~(ICANON | ECHO);               // no Enter needed, nothing shown
        raw.c_cc[VMIN] = 1;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    int c = getchar();

    if(is_tty && c == 27){                             // arrow keys send ESC [ A ...: swallow them
        raw.c_cc[VMIN] = 0;                            // so a stray "A" isn't read as a choice
        raw.c_cc[VTIME] = 1;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
        while(getchar() != EOF) {}
        clearerr(stdin);
        c = 0;
    }

    if(is_tty) tcsetattr(STDIN_FILENO, TCSANOW, &old);
    return c == EOF ? -1 : c;
#endif
}

void term_readline(char *buf, int size){
    fflush(stdout);
    if(fgets(buf, size, stdin) == NULL){
        buf[0] = '\0';
        return;
    }
    if(strchr(buf, '\n') == NULL){                     // too long: throw away the rest of the line
        int ch;
        while((ch = getchar()) != '\n' && ch != EOF) {}
    }
    buf[strcspn(buf, "\r\n")] = '\0';
}

void term_bold(int on)      { fputs(on ? "\033[1m" : "\033[22m", stdout); }
void term_dim(int on)       { fputs(on ? "\033[2m" : "\033[22m", stdout); }
void term_underline(int on) { fputs(on ? "\033[4m" : "\033[24m", stdout); }
void term_reset(void)       { fputs("\033[0m", stdout); }

void term_color(int color){
    if(color <= 0) fputs("\033[39m", stdout);
    else           printf("\033[%dm", 30 + color);
}
