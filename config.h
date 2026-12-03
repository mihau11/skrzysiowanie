#pragma once
#include <stdlib.h>
#include <ncurses.h>
#include <locale.h>
typedef struct {
	int pp;
	int wz;
	int trwanie;
} faza;
typedef struct {
	int polnoc;
	int poludnie;
	int wschod;
	int zachod;
} _pasy;
extern _pasy pasy;
extern faza fazy[4];
extern const int WYS;
extern const int SZE;
extern const int RZMT;
extern const int czerwony;
extern const int zielony;
extern const unsigned char kraw;
