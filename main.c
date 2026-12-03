#include "rysuj.h"
#include "menu.h"
#include "auta.h"

int main(void){
	setlocale(LC_ALL, "");
	initscr();cbreak();noecho();start_color(); use_default_colors(); curs_set(0);
	WINDOW *win = newwin(WYS, SZE, 0, 0);
	keypad(win, TRUE);
	init_pair(zielony, COLOR_YELLOW, COLOR_GREEN);
	init_pair(czerwony, COLOR_YELLOW, COLOR_RED);
	wtimeout(win, 100);

	
	if (menu(win) != 403) skrzyzowanie(win);
	
	free(auta.smchd);endwin();return 0;
}
