#include "menu.h"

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


int menu(WINDOW *win){
	int trwanie_fazy[3] = {5, 5, 2};
	int rzad = 0;
	char *etykieta[3] = {"Światła północ-południe: ", "Światła wschód-zachód: ", "Þrzerwa między fazami: "};
	while(1){
		werase(win); box(win,0,0);

		for(int i = 0; i < 3; i++){
			if (rzad == i) wattron(win, A_REVERSE);
			mvwprintw(win, 2 + i, 2, "%s%d%s", etykieta[i], trwanie_fazy[i], "s");
			if (rzad == i) wattroff(win, A_REVERSE);
		}
		mvwprintw(win, 7,2,"KONFIGURACJA ILOŚĆ PASÓW");
		pasy_v(win, 10, 7, pasy.polnoc);  // N
		pasy_h(win, 15, pasy.polnoc + pasy.poludnie + 7, pasy.wschod);  // E
		pasy_v(win, 10 + 5 + pasy.zachod + pasy.wschod, 5 + pasy.polnoc + 2, pasy.poludnie); // S
		pasy_h(win, 15 + pasy.wschod, 2, pasy.zachod);  // W
		
		int in = wgetch(win);
		if (in == 'q') return 403;
		if (in == '\n') {
			fazy[0].trwanie=trwanie_fazy[0]*10;
			fazy[2].trwanie=trwanie_fazy[1]*10;
			fazy[1].trwanie=fazy[3].trwanie=trwanie_fazy[2]*10;
			return 200;
		}
		if (in == KEY_UP) rzad = ( rzad + 2) % 3;
		if (in == KEY_DOWN) rzad = ( rzad + 1) % 3;
		if (in == KEY_LEFT && trwanie_fazy[rzad]>0) trwanie_fazy[rzad]--;
		if (in == KEY_RIGHT) trwanie_fazy[rzad]++;
		if (in == 'p') pasy.polnoc++;
		if (in == 'u') pasy.poludnie++;
		if (in == 'w') pasy.wschod++;
		if (in == 'z') pasy.zachod++;
		if (in == 'P' && pasy.polnoc > 1) pasy.polnoc--;
		if (in == 'U' && pasy.poludnie > 1) pasy.poludnie--;
		if (in == 'W' && pasy.wschod > 1) pasy.wschod--;
		if (in == 'Z' && pasy.zachod > 1) pasy.zachod--;
		
	}
}
