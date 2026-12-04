#pragma once
#include "config.h"

/* Zwraca 200 (start), 201 (wczytaj zapis) lub 403 (wyjdz). sciezka: bufor min. 256 zn. */
int menu(WINDOW *win, char *sciezka);
