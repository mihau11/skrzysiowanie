#pragma once
#include "symulacja.h"
#include "scenariusz.h"

#define PLIK_STANU "stan.sav"

int zapisz_stan(const char *sciezka, stan_symulacji *s, scenariusz *scen);
int wczytaj_stan(const char *sciezka, stan_symulacji *s, scenariusz *scen);
