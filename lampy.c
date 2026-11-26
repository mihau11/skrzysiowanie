#include "lampy.h"
void polnoc_l(WINDOW *win, int kol){
	wattron(win,COLOR_PAIR(kol));
	mvwaddch(win, RZMT * 6    , RZMT * 6, 'N');
	mvwaddch(win, RZMT * 6    , RZMT * 6 + 1, 'N');
	wattroff(win,COLOR_PAIR(kol));
}
void zachod_l(WINDOW *win, int kol){
	wattron(win,COLOR_PAIR( kol));
	mvwaddch(win, RZMT * 6 + 1, RZMT * 6, 'W');
	mvwaddch(win, RZMT * 6 + 2, RZMT * 6, 'W');
	wattroff(win,COLOR_PAIR(kol));
}

void wschod_l(WINDOW *win, int kol){
	wattron(win,COLOR_PAIR(kol));
	mvwaddch(win, RZMT * 6 + 1, RZMT * 6 + 2, 'E');
	mvwaddch(win, RZMT * 6    , RZMT * 6 + 2, 'E');
	wattroff(win,COLOR_PAIR(kol));
}

void poludnie_l(WINDOW *win, int kol){
	wattron(win,COLOR_PAIR(kol));
	mvwaddch(win, RZMT * 6 + 2, RZMT * 6 + 1, 'S');
	mvwaddch(win, RZMT * 6 + 2, RZMT * 6 + 2, 'S');
	wattroff(win,COLOR_PAIR(kol));
}

void kraweszniki(WINDOW *win){
	for (int i = 0; i< RZMT * 4; i++){
		mvwaddch(win, i + 1, RZMT * 4,kraw);
		mvwaddch(win, i + 1, RZMT * 8 + 2, kraw);
		mvwaddch(win, RZMT * 4 + 1, i + 1, kraw);
		mvwaddch(win, RZMT * 8 + 1, i + 1, kraw);

		mvwaddch(win, i + RZMT * 8 + 2, RZMT * 4, kraw);
		mvwaddch(win, i + RZMT * 8 + 2, RZMT * 8 + 2, kraw);
		mvwaddch(win, RZMT * 4 + 1, i + RZMT * 8 + 2, kraw);
		mvwaddch(win, RZMT * 8 + 1, i + RZMT * 8 + 2, kraw);
	}
}
