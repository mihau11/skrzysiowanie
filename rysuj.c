#include "rysuj.h"
void polnoc_l(WINDOW *win, int kol){
	wattron(win,COLOR_PAIR(kol));
	mvwaddch(win, RZMT * (4+pasy.wschod)+2, RZMT * (4+pasy.polnoc)+2, 'N');
	mvwaddch(win, RZMT * (4+pasy.wschod)+2, RZMT * (5+pasy.polnoc), 'N');
	wattroff(win,COLOR_PAIR(kol));
}
void zachod_l(WINDOW *win, int kol){
	wattron(win,COLOR_PAIR( kol));
	mvwaddch(win, RZMT * (5+pasy.wschod), RZMT * (4+pasy.polnoc)+2, 'W');
	mvwaddch(win, RZMT * (5+pasy.wschod)+1, RZMT * (4+pasy.polnoc)+2, 'W');
	wattroff(win,COLOR_PAIR(kol));
}

void wschod_l(WINDOW *win, int kol){
	wattron(win,COLOR_PAIR(kol));
	mvwaddch(win, RZMT * (4+pasy.wschod)+2, RZMT * (5+pasy.polnoc)+1, 'E');
	mvwaddch(win, RZMT * (5+pasy.wschod), RZMT *(5+pasy.polnoc)+1, 'E');
	wattroff(win,COLOR_PAIR(kol));
}

void poludnie_l(WINDOW *win, int kol){
	wattron(win,COLOR_PAIR(kol));
	mvwaddch(win, RZMT * (5+pasy.wschod)+1, RZMT * (5+pasy.polnoc), 'S');
	mvwaddch(win, RZMT * (5+pasy.wschod)+1, RZMT * (5+pasy.polnoc)+1, 'S');
	wattroff(win,COLOR_PAIR(kol));
}

void kraweszniki(WINDOW *win){
	for (int i = 0; i< RZMT * 4; i++){
		//północ
		mvwaddch(win, i + 1, RZMT * 4+1,kraw);
		mvwaddch(win, i + 1, RZMT * (5+pasy.polnoc+pasy.poludnie) + 2, kraw);
		//zachód
		mvwaddch(win, RZMT * 4 + 1, i + 1, kraw);
		mvwaddch(win, RZMT * (5+pasy.zachod+pasy.wschod) + 2, i + 1, kraw);
		//południe
		mvwaddch(win, i + RZMT * (6+pasy.zachod+pasy.wschod), RZMT * 4+1, kraw);
		mvwaddch(win, i + RZMT * (6+pasy.zachod+pasy.wschod), RZMT * (5+pasy.polnoc+pasy.poludnie)+2, kraw);
		//wschód
		mvwaddch(win, RZMT * 4 + 1, i + RZMT * (6+pasy.polnoc+pasy.poludnie), kraw);
		mvwaddch(win, RZMT * (5+pasy.wschod+pasy.zachod) + 2, i + RZMT * (6+pasy.polnoc+pasy.poludnie), kraw);
	}
}


void das_auto(WINDOW *win, int x, int y){
	for(int i=0; i<3; i++){
		for(int j=0;j<3;j++){
			mvwaddch(win, x+i, y+j, 'A');
		}
	}
}

void skrzyzowanie(WINDOW *win){
	int i = 0;
	int x=11,y=11;//auto
	int stoper = fazy[i].trwanie;
	double czas = .0;
	while(1){
		werase(win);box(win,0,0);
		das_auto(win, x, y);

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
		//auto
		if(we == 'w') x--;
		if(we == 's') x++;
		if(we == 'd') y++;
		if(we == 'a') y--;
				
		stoper--;
		if(stoper<=0){
			i = (i+1) % 2;
			stoper = fazy[i].trwanie;
		}
		czas+=0.1;
	}
}
