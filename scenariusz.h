#pragma once
#include "config.h"

typedef struct {
	int krok;
	int kier; /* POLNOC / POLUDNIE / WSCHOD / ZACHOD */
	int pas;  /* 0-based, domyslnie 0 */
} zdarzenie;

typedef struct {
	zdarzenie *zdarzenia;
	int ile;
} scenariusz;

/* Zwraca 0 gdy OK, >0 = liczba pominiętych błędnych linii, <0 = błąd otwarcia pliku */
int  wczytaj_scenariusz(const char *sciezka, scenariusz *out);
void zwolnij_scenariusz(scenariusz *s);
