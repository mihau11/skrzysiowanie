#pragma once
#include "scenariusz.h"
#include <ncurses.h>

typedef struct {
	int obsluzonych;
	int max_kolejka[KIER_ILE];
	long long suma_czekania;
} statystyki;

void symulacja(WINDOW *win, scenariusz *scen);
