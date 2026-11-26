#include "menu.h"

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

		int in = wgetch(win);
		if (in == 'q') return 403;
		if (in == '\n') return 200;
		if (in == KEY_UP) rzad = ( rzad + 2) % 3;
		if (in == KEY_DOWN) rzad = ( rzad + 1) % 3;
		if (in == KEY_LEFT && trwanie_fazy[rzad]>0) trwanie_fazy[rzad]--;
		if (in == KEY_RIGHT) trwanie_fazy[rzad]++;
		
	}
}
