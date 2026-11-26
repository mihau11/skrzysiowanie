#include "lampy.h"

int main(void){
	initscr();cbreak();noecho();start_color(); use_default_colors(); curs_set(0);
	WINDOW *win = newwin(WYS, SZE, 0, 0);
	init_pair(zielony, COLOR_YELLOW, COLOR_GREEN);
	init_pair(czerwony, COLOR_YELLOW, COLOR_RED);
	wtimeout(win, 100);


	struct faza {
		int ns;
		int we;
	};
	int i = 0;
	struct faza fazy[4] = {{zielony, czerwony}, {czerwony, czerwony}, {czerwony,zielony}, {czerwony,czerwony}};
	while(1){
		werase(win);box(win,0,0);

		kraweszniki(win);
		
		polnoc_l(win, fazy[i].ns);
		poludnie_l(win, fazy[i].ns);
		wschod_l(win, fazy[i].we);
		zachod_l(win, fazy[i].we);

		int we = wgetch(win);
		if(we == 'q') break;
		i = ++i % 4;
	}
	endwin();return 0;
}
