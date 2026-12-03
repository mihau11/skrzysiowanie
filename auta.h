#pragma once
#include "config.h"

typedef struct {
	int x;
	int y;
	int kier;
	int pas;
	int narodziny;
	char *dowod;
} samochod;
typedef struct {
	size_t rzm;
	samochod *smchd;
} _auta;
extern _auta auta;
void dodaj_auto(samochod s);
void usun_auto(int index);
