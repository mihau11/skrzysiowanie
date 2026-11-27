#pragma once
#include <ncurses.h>
#include <locale.h>
struct faza {
	int pp;
	int wz;
	int trwanie;
};
struct _pasy {
	int polnoc;
	int poludnie;
	int wschod;
	int zachod;
};
extern struct _pasy pasy;
extern struct faza fazy[4];
extern const int WYS;
extern const int SZE;
extern const int RZMT;
extern const int czerwony;
extern const int zielony;
extern const unsigned char kraw;
