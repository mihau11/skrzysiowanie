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

static void rysuj_auto(WINDOW *win, int row, int col, int kier, samochod s) {
	if (row < 1 || row + 2 >= WYS || col < 1 || col + 2 >= SZE) return;
	char id_s[4], kr_s[4];
	snprintf(id_s, 4, "%03x", s.id % 0x1000);
	snprintf(kr_s, 4, "%03d", s.narodziny % 1000);
	switch (kier) {
		case POLNOC: /* jedzie na południe, przód na dole */
			mvwprintw(win, row,     col, "%s",  id_s);
			mvwprintw(win, row + 1, col, "%s",  kr_s);
			mvwprintw(win, row + 2, col, "vvv");
			break;
		case POLUDNIE: /* jedzie na północ, przód na górze */
			mvwprintw(win, row,     col, "^^^");
			mvwprintw(win, row + 1, col, "%s",  kr_s);
			mvwprintw(win, row + 2, col, "%s",  id_s);
			break;
		case ZACHOD: /* jedzie na wschód (prawo), przód po prawej */
			for (int r = 0; r < 3; r++) {
				mvwaddch(win, row + r, col,     (unsigned char)id_s[r]);
				mvwaddch(win, row + r, col + 1, (unsigned char)kr_s[r]);
				mvwaddch(win, row + r, col + 2, '>');
			}
			break;
		case WSCHOD: /* jedzie na zachód (lewo), przód po lewej */
			for (int r = 0; r < 3; r++) {
				mvwaddch(win, row + r, col,     '<');
				mvwaddch(win, row + r, col + 1, (unsigned char)kr_s[r]);
				mvwaddch(win, row + r, col + 2, (unsigned char)id_s[r]);
			}
			break;
	}
}

static void rysuj_kolejki(WINDOW *win) {
	int i, p, n;

	/* Polnoc: pionowa droga nad skrzyzowaniem, auta stoja od dolu ku gorze */
	for (p = 0; p < pasy.polnoc; p++) {
		int col = RZMT * 4 + 2 + p * RZMT;
		n = kolejka_rozmiar_pas(POLNOC, p);
		for (i = 0; i < n; i++) {
			int row = RZMT * 4 - 2 - 3 * i;
			if (row < 1) break;
			rysuj_auto(win, row, col, POLNOC, kolejka_peek(POLNOC, p, i));
		}
	}

	/* Poludnie: pionowa droga pod skrzyzowaniem, auta stoja od gory ku dolowi */
	int row_po = RZMT * (5 + pasy.wschod + pasy.zachod) + 3;
	for (p = 0; p < pasy.poludnie; p++) {
		int col = RZMT * (4 + pasy.polnoc) + 6 + p * RZMT;
		n = kolejka_rozmiar_pas(POLUDNIE, p);
		for (i = 0; i < n; i++) {
			int row = row_po + 3 * i;
			if (row + 2 >= WYS - 1) break;
			rysuj_auto(win, row, col, POLUDNIE, kolejka_peek(POLUDNIE, p, i));
		}
	}

	/* Zachod: pozioma droga na lewo, auta stoja od prawej ku lewej */
	for (p = 0; p < pasy.zachod; p++) {
		int row = RZMT * (4 + pasy.wschod) + 6 + p * RZMT;
		n = kolejka_rozmiar_pas(ZACHOD, p);
		for (i = 0; i < n; i++) {
			int col = RZMT * 4 - 2 - 3 * i;
			if (col < 1) break;
			rysuj_auto(win, row, col, ZACHOD, kolejka_peek(ZACHOD, p, i));
		}
	}

	/* Wschod: pozioma droga na prawo, auta stoja od lewej ku prawej */
	int col_ws = RZMT * (5 + pasy.polnoc + pasy.poludnie) + 3;
	for (p = 0; p < pasy.wschod; p++) {
		int row = RZMT * 4 + 2 + p * RZMT;
		n = kolejka_rozmiar_pas(WSCHOD, p);
		for (i = 0; i < n; i++) {
			int col = col_ws + 3 * i;
			if (col + 2 >= SZE - 1) break;
			rysuj_auto(win, row, col, WSCHOD, kolejka_peek(WSCHOD, p, i));
		}
	}
}

void rysuj_symulacje(WINDOW *win, int faza_i, int krok) {
	werase(win); box(win, 0, 0);
	kraweszniki(win);
	rysuj_kolejki(win);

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
