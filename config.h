#pragma once
#include <ncurses.h>
#include <locale.h>
struct faza {
	int pp;
	int wz;
	int trwanie;
};
extern struct faza fazy[4];
extern const int WYS;
extern const int SZE;
extern const int RZMT;
extern const int czerwony;
extern const int zielony;
extern const unsigned char kraw;
