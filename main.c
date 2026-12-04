#include "rysuj.h"
#include "menu.h"
#include "symulacja.h"
#include "scenariusz.h"
#include "stan.h"

int main(void){
	setlocale(LC_ALL, "");
	initscr(); cbreak(); noecho(); start_color(); use_default_colors(); curs_set(0);
	WINDOW *win = newwin(WYS, SZE, 0, 0);
	keypad(win, TRUE);
	init_pair(zielony, COLOR_YELLOW, COLOR_GREEN);
	init_pair(czerwony, COLOR_YELLOW, COLOR_RED);

	char sciezka[256] = "";

	while (1) {
		int ret = menu(win, sciezka);
		if (ret == 403) break;

		scenariusz scen = {NULL, 0};

		if (ret == 201) {
			/* wczytaj zapisany stan (g) */
			stan_symulacji stan = {{0, {0,0,0,0}, {0,0,0,0}, 0}, 0, 0, 0, 0, 0};
			int err = wczytaj_stan(PLIK_STANU, &stan, &scen);
			if (err != 0) {
				wtimeout(win, -1);
				werase(win); box(win, 0, 0);
				mvwprintw(win, 2, 2, "Blad odczytu zapisu: %s (kod %d)", PLIK_STANU, err);
				mvwprintw(win, 3, 2, "Nacisnij dowolny klawisz...");
				wrefresh(win);
				wgetch(win);
				continue;
			}
			symulacja(win, &scen, &stan);
			zwolnij_scenariusz(&scen);
			continue;
		}

		/* normalny start */
		int err = wczytaj_scenariusz(sciezka, &scen);

		if (err < 0) {
			wtimeout(win, -1);
			werase(win); box(win, 0, 0);
			mvwprintw(win, 2, 2, "Blad: nie mozna otworzyc pliku: %s", sciezka);
			mvwprintw(win, 3, 2, "Nacisnij dowolny klawisz...");
			wrefresh(win);
			wgetch(win);
			continue;
		}
		if (err > 0) {
			wtimeout(win, -1);
			werase(win); box(win, 0, 0);
			mvwprintw(win, 2, 2, "Uwaga: %d niepoprawnych linii pominieto.", err);
			mvwprintw(win, 3, 2, "Nacisnij dowolny klawisz aby kontynuowac...");
			wrefresh(win);
			wgetch(win);
		}

		symulacja(win, &scen, NULL);
		zwolnij_scenariusz(&scen);
	}

	endwin();
	return 0;
}
