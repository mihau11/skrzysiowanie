#include "rysuj.h"
#include "menu.h"
#include "symulacja.h"
#include "scenariusz.h"

int main(void){
	setlocale(LC_ALL, "");
	initscr(); cbreak(); noecho(); start_color(); use_default_colors(); curs_set(0);
	WINDOW *win = newwin(WYS, SZE, 0, 0);
	keypad(win, TRUE);
	init_pair(zielony, COLOR_YELLOW, COLOR_GREEN);
	init_pair(czerwony, COLOR_YELLOW, COLOR_RED);

	char sciezka[256] = "";

	while (1) {
		if (menu(win, sciezka) == 403) break;

		scenariusz scen = {NULL, 0};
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

		symulacja(win, &scen);
		zwolnij_scenariusz(&scen);
	}

	endwin();
	return 0;
}
