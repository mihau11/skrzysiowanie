#include "auta.h"

_auta auta = {0,NULL};

void dodaj_auto(samochod s){
	auta.rzm++;
	samochod *tmp = realloc(auta.smchd, auta.rzm * sizeof *auta.smchd);
	auta.smchd = tmp;
	auta.smchd[auta.rzm-1] = s;
}
