#pragma once
#include "scenariusz.h"
#include <ncurses.h>

typedef struct {
    int obsluzonych;
    int obsluzonych_kier[KIER_ILE]; /* liczba obsluzonych per kierunek */
    int max_kolejka[KIER_ILE];
    long long suma_czekania;
} statystyki;

typedef struct {
    int krok;
    int faza_i;
    int faza_stop;
    int nast;
    int auto_id;
    statystyki stat;
} stan_symulacji;

/* stan_start != NULL => wznow z zapisanego stanu */
void symulacja(WINDOW *win, scenariusz *scen, stan_symulacji *stan_start);
