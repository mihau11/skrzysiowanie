#include "menu.h"
#include "stan.h"
#include <string.h>
#include <stdio.h>

static void pasy_v(WINDOW *win, int rzad, int kol, int n) {
	for (int i = 0; i < n; i++)
		for (int j = 0; j < 5; j++)
			mvwaddch(win, rzad + j, kol + i, 'X');
}

static void pasy_h(WINDOW *win, int rzad, int kol, int n) {
	for (int i = 0; i < n; i++)
		for (int j = 0; j < 5; j++)
			mvwaddch(win, rzad + i, kol + j, 'X');
}

/* zwraca 200=start, 201=wczytaj zapis, 403=wyjdz */
int menu(WINDOW *win, char *sciezka) {
	int trwanie_fazy[2] = {5, 5};
	int rzad = 0;
	const int N_RZEDOW = 8; /* liczba wybieralnych wierszy */
	const char *etykieta[2] = {"Swiatla polnoc-poludnie: ", "Swiatla wschod-zachod:   "};
	static const char *nazwy_kier[KIER_ILE] = {"N", "S", "E", "W"};

	if (sciezka[0] == '\0') {
		const char *domyslny = "scenariusz.txt";
		int i;
		for (i = 0; domyslny[i]; i++) sciezka[i] = domyslny[i];
		sciezka[i] = '\0';
	}

	wtimeout(win, -1);

	while (1) {
		werase(win); box(win, 0, 0);

		/* rzad 0,1: czasy swiatel */
		for (int i = 0; i < 2; i++) {
			if (rzad == i) wattron(win, A_REVERSE);
			mvwprintw(win, 2 + i, 2, "%s%ds", etykieta[i], trwanie_fazy[i]);
			if (rzad == i) wattroff(win, A_REVERSE);
		}

		/* rzad 2: plik scenariusza */
		if (rzad == 2) wattron(win, A_REVERSE);
		mvwprintw(win, 4, 2, "Plik scenariusza: %s", sciezka);
		if (rzad == 2) wattroff(win, A_REVERSE);

		/* rzad 3: ziarno */
		if (rzad == 3) wattron(win, A_REVERSE);
		if (losowy.ziarno == 0)
			mvwprintw(win, 6, 2, "Ziarno RNG: losowe (czas)");
		else
			mvwprintw(win, 6, 2, "Ziarno RNG: %d", losowy.ziarno);
		if (rzad == 3) wattroff(win, A_REVERSE);

		/* rzad 4-7: prawdopodobienstwa per kierunek */
		for (int k = 0; k < KIER_ILE; k++) {
			if (rzad == 4 + k) wattron(win, A_REVERSE);
			mvwprintw(win, 7 + k, 2, "Losowe pojazdy %s: %3d%%", nazwy_kier[k], losowy.prob[k]);
			if (rzad == 4 + k) wattroff(win, A_REVERSE);
		}

		/* info o zapisanym stanie */
		{
			FILE *chk = fopen(PLIK_STANU, "r");
			if (chk) {
				fclose(chk);
				mvwprintw(win, 12, 2, "L=wczytaj zapis (%s)", PLIK_STANU);
			}
		}

		mvwprintw(win, 14, 2, "KONFIGURACJA ILOSC PASOW (p/P u/U w/W z/Z)");
		pasy_v(win, 17,                              7,                                pasy.polnoc);
		pasy_h(win, 22, pasy.polnoc + pasy.poludnie + 7,                              pasy.wschod);
		pasy_v(win, 17 + 5 + pasy.zachod + pasy.wschod, 5 + pasy.polnoc + 2,         pasy.poludnie);
		pasy_h(win, 22 + pasy.wschod,                2,                               pasy.zachod);

		mvwprintw(win, WYS-2, 2, "ENTER=start  q=wyjdz  L=zapis  strzalki=nawigacja");

		int in = wgetch(win);
		if (in == 'q') return 403;
		if (in == 'L' || in == 'l') {
			FILE *chk = fopen(PLIK_STANU, "r");
			if (chk) { fclose(chk); return 201; }
		}
		if (in == '\n') {
			fazy[0].trwanie = trwanie_fazy[0];
			fazy[1].trwanie = trwanie_fazy[1];
			return 200;
		}
		if (in == KEY_UP)   rzad = (rzad + N_RZEDOW - 1) % N_RZEDOW;
		if (in == KEY_DOWN) rzad = (rzad + 1) % N_RZEDOW;

		/* sterowanie wartosciami liczbowymi */
		if (rzad < 2) {
			if (in == KEY_LEFT  && trwanie_fazy[rzad] > 1) trwanie_fazy[rzad]--;
			if (in == KEY_RIGHT) trwanie_fazy[rzad]++;
		}
		if (rzad == 3) {
			if (in == KEY_LEFT  && losowy.ziarno > 0)   losowy.ziarno--;
			if (in == KEY_RIGHT && losowy.ziarno < 9999) losowy.ziarno++;
		}
		if (rzad >= 4 && rzad <= 7) {
			int k = rzad - 4;
			if (in == KEY_LEFT  && losowy.prob[k] > 0)   losowy.prob[k]--;
			if (in == KEY_RIGHT && losowy.prob[k] < 100)  losowy.prob[k]++;
		}

		/* edycja nazwy pliku */
		if (rzad == 2) {
			int len = (int)strlen(sciezka);
			if ((in == KEY_BACKSPACE || in == 127 || in == 8) && len > 0)
				sciezka[len - 1] = '\0';
			else if (in >= 32 && in < 127 && len < 254) {
				sciezka[len]     = (char)in;
				sciezka[len + 1] = '\0';
			}
		}

		/* sterowanie pasami (dostepne zawsze) */
		if (in == 'p') pasy.polnoc++;
		if (in == 'u') pasy.poludnie++;
		if (in == 'w') pasy.wschod++;
		if (in == 'z') pasy.zachod++;
		if (in == 'P' && pasy.polnoc  > 1) pasy.polnoc--;
		if (in == 'U' && pasy.poludnie > 1) pasy.poludnie--;
		if (in == 'W' && pasy.wschod  > 1) pasy.wschod--;
		if (in == 'Z' && pasy.zachod  > 1) pasy.zachod--;
	}
}
