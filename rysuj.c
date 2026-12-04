#include "rysuj.h"
#include "kolejka.h"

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
		mvwaddch(win, i + 1, RZMT * 4+1,kraw);
		mvwaddch(win, i + 1, RZMT * (5+pasy.polnoc+pasy.poludnie) + 2, kraw);
		mvwaddch(win, RZMT * 4 + 1, i + 1, kraw);
		mvwaddch(win, RZMT * (5+pasy.zachod+pasy.wschod) + 2, i + 1, kraw);
		mvwaddch(win, i + RZMT * (6+pasy.zachod+pasy.wschod), RZMT * 4+1, kraw);
		mvwaddch(win, i + RZMT * (6+pasy.zachod+pasy.wschod), RZMT * (5+pasy.polnoc+pasy.poludnie)+2, kraw);
		mvwaddch(win, RZMT * 4 + 1, i + RZMT * (6+pasy.polnoc+pasy.poludnie), kraw);
		mvwaddch(win, RZMT * (5+pasy.wschod+pasy.zachod) + 2, i + RZMT * (6+pasy.polnoc+pasy.poludnie), kraw);
	}
}

void rysuj_symulacje(WINDOW *win, int faza_i, int krok) {
	werase(win); box(win, 0, 0);
	kraweszniki(win);

	polnoc_l(win,  fazy[faza_i].pp);
	poludnie_l(win, fazy[faza_i].pp);
	wschod_l(win,  fazy[faza_i].wz);
	zachod_l(win,  fazy[faza_i].wz);

	mvwprintw(win, 1, 1, "Krok: %d", krok);
	mvwprintw(win, 1, 15, "P:%-3d  Po:%-3d  W:%-3d  Z:%-3d",
	          kolejka_rozmiar_kier(POLNOC),
	          kolejka_rozmiar_kier(POLUDNIE),
	          kolejka_rozmiar_kier(WSCHOD),
	          kolejka_rozmiar_kier(ZACHOD));

	mvwprintw(win, WYS-2, 1, "q=wyjdz  z=pauza  r=wznow");
	wrefresh(win);
}
