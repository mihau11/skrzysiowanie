#include "rysuj.h"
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

void skrzyzowanie(WINDOW *win){
	int i = 0;
	int stoper = fazy[i].trwanie;
	double czas = .0;
	while(1){
		werase(win);box(win,0,0);

		kraweszniki(win);

		mvwprintw(win, 1,1,"%.1fs", czas);
		
		polnoc_l(win, fazy[i].pp);
		poludnie_l(win, fazy[i].pp);
		wschod_l(win, fazy[i].wz);
		zachod_l(win, fazy[i].wz);

		int we = wgetch(win);
		if(we == 'q') break;
		if(we == 'z') wtimeout(win, -11);
		if(we == 'r') wtimeout(win, 100);
		
		stoper--;
		if(stoper<=0){
			i = (i+1) % 4;
			stoper = fazy[i].trwanie;
		}
		czas+=0.1;
	}
}
