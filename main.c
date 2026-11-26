#include "rysuj.h"
#include "menu.h"

int main(void){
	setlocale(LC_ALL, "");
	initscr();cbreak();noecho();start_color(); use_default_colors(); curs_set(0);keypad(stdscr, TRUE);
	WINDOW *win = newwin(WYS, SZE, 0, 0);
	init_pair(zielony, COLOR_YELLOW, COLOR_GREEN);
	init_pair(czerwony, COLOR_YELLOW, COLOR_RED);
	wtimeout(win, 100);

	if (menu(win) != 403) skrzyzowanie(win);
	
	endwin();return 0;
}
