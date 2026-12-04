#pragma once
#include "config.h"

/* Zwraca 200 (potwierdz) lub 403 (wyjdz). sciezka to bufor min. 256 znaków. */
int menu(WINDOW *win, char *sciezka);
