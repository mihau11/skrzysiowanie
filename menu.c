#include "menu.h"
#include <string.h>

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

int menu(WINDOW *win, char *sciezka) {
	int trwanie_fazy[2] = {5, 5};
	int rzad = 0;
	const char *etykieta[2] = {"Swiatla polnoc-poludnie: ", "Swiatla wschod-zachod:   "};

	if (sciezka[0] == '\0') {
		const char *domyslny = "scenariusz.txt";
		int i;
		for (i = 0; domyslny[i]; i++) sciezka[i] = domyslny[i];
		sciezka[i] = '\0';
	}

	wtimeout(win, -1);

	while (1) {
		werase(win); box(win, 0, 0);

		for (int i = 0; i < 2; i++) {
			if (rzad == i) wattron(win, A_REVERSE);
			mvwprintw(win, 2 + i, 2, "%s%ds", etykieta[i], trwanie_fazy[i]);
			if (rzad == i) wattroff(win, A_REVERSE);
		}

		if (rzad == 2) wattron(win, A_REVERSE);
		mvwprintw(win, 4, 2, "Plik scenariusza: %s", sciezka);
		if (rzad == 2) wattroff(win, A_REVERSE);

		mvwprintw(win, 7, 2, "KONFIGURACJA ILOSC PASOW (p/P u/U w/W z/Z)");
		pasy_v(win, 10,                              7,                                pasy.polnoc);
		pasy_h(win, 15, pasy.polnoc + pasy.poludnie + 7,                              pasy.wschod);
		pasy_v(win, 10 + 5 + pasy.zachod + pasy.wschod, 5 + pasy.polnoc + 2,         pasy.poludnie);
		pasy_h(win, 15 + pasy.wschod,                2,                               pasy.zachod);

		mvwprintw(win, WYS-2, 2, "ENTER=start  q=wyjdz  strzalki=nawigacja");

		int in = wgetch(win);
		if (in == 'q') return 403;
		if (in == '\n') {
			fazy[0].trwanie = trwanie_fazy[0] * 10;
			fazy[1].trwanie = trwanie_fazy[1] * 10;
			return 200;
		}
		if (in == KEY_UP)   rzad = (rzad + 2) % 3;
		if (in == KEY_DOWN) rzad = (rzad + 1) % 3;

		/* sterowanie wartościami liczbowymi */
		if (rzad < 2) {
			if (in == KEY_LEFT  && trwanie_fazy[rzad] > 1) trwanie_fazy[rzad]--;
			if (in == KEY_RIGHT) trwanie_fazy[rzad]++;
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

		/* sterowanie pasami (dostępne zawsze) */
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
