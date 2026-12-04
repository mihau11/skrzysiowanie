#include "symulacja.h"
#include "kolejka.h"
#include "rysuj.h"

static void obsluz_kierunek(int kier, int krok, statystyki *stat) {
	int n = pasy_kier(kier);
	for (int p = 0; p < n; p++) {
		if (!kolejka_pusta(kier, p)) {
			samochod s = dequeue(kier, p);
			stat->obsluzonych++;
			stat->suma_czekania += (krok - s.narodziny);
		}
	}
}

static void pokaz_podsumowanie(WINDOW *win, statystyki *stat, int kroki) {
	static const char *nazwy[KIER_ILE] = {"Polnoc", "Poludnie", "Wschod", "Zachod"};
	wtimeout(win, -1);
	werase(win); box(win, 0, 0);
	mvwprintw(win, 1, 2, "=== PODSUMOWANIE SYMULACJI ===");
	mvwprintw(win, 3, 2, "Liczba krokow:          %d", kroki);
	mvwprintw(win, 4, 2, "Obsluzonych pojazdow:   %d", stat->obsluzonych);
	if (stat->obsluzonych > 0)
		mvwprintw(win, 5, 2, "Sredni czas oczekiwania: %.1f krokow",
		          (double)stat->suma_czekania / stat->obsluzonych);
	mvwprintw(win, 7, 2, "Maksymalne dlugosci kolejek:");
	for (int k = 0; k < KIER_ILE; k++)
		mvwprintw(win, 8 + k, 4, "%-10s %d", nazwy[k], stat->max_kolejka[k]);
	mvwprintw(win, 13, 2, "Nacisnij dowolny klawisz...");
	wrefresh(win);
	wgetch(win);
}

void symulacja(WINDOW *win, scenariusz *scen) {
	statystyki stat = {0, {0,0,0,0}, 0};
	int faza_i    = 0;
	int faza_stop = fazy[0].trwanie;
	int krok      = 0;
	int nast       = 0;  /* indeks następnego zdarzenia w scenariuszu */
	int auto_id   = 0;

	int max_krok = (scen->ile > 0 ? scen->zdarzenia[scen->ile-1].krok : 0) + 500;

	resetuj_kolejki();
	wtimeout(win, 1000);

	while (krok <= max_krok || !wszystkie_puste()) {

		/* 1. dodaj pojazdy z scenariusza */
		while (nast < scen->ile && scen->zdarzenia[nast].krok <= krok) {
			zdarzenie *z = &scen->zdarzenia[nast++];
			int p = (z->pas < pasy_kier(z->kier)) ? z->pas : 0;
			samochod s = {auto_id++, z->kier, p, krok};
			enqueue(z->kier, p, s);
		}

		/* 2. obsłuż jeden pojazd per pas na zielonym */
		if (fazy[faza_i].pp == zielony) {
			obsluz_kierunek(POLNOC,   krok, &stat);
			obsluz_kierunek(POLUDNIE, krok, &stat);
		}
		if (fazy[faza_i].wz == zielony) {
			obsluz_kierunek(WSCHOD,  krok, &stat);
			obsluz_kierunek(ZACHOD,  krok, &stat);
		}

		/* 3. aktualizuj statystyki max kolejek */
		for (int k = 0; k < KIER_ILE; k++) {
			int r = kolejka_rozmiar_kier(k);
			if (r > stat.max_kolejka[k]) stat.max_kolejka[k] = r;
		}

		/* 4. rysuj */
		rysuj_symulacje(win, faza_i, krok);

		/* 5. aktualizuj fazę świateł */
		if (--faza_stop <= 0) {
			faza_i = (faza_i + 1) % 2;
			faza_stop = fazy[faza_i].trwanie;
		}

		/* 6. wejście */
		int we = wgetch(win);
		if (we == 'q') goto koniec;
		if (we == 'z') wtimeout(win, -1);
		if (we == 'r') wtimeout(win, 1000);

		krok++;
	}

koniec:
	pokaz_podsumowanie(win, &stat, krok);
}
