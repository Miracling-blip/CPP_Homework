#ifndef _GUI_H_
#define _GUI_H_
#include <ncurses.h>

class Gui {
    int row;
    int col;
    WINDOW* win;
public:
    Gui ():row(20),col(50) {init();}
    ~Gui() {endwin();}
    void init();
    int get();
    void paintat(int, int, char);
    void printMsg(int row, int col, const char* prompt);
    void clear();
    void redraw();
    void end() {endwin();}
};
#endif
