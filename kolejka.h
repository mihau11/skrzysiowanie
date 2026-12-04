#pragma once
#include "auta.h"

typedef struct {
	samochod dane[MAX_KOLEJKA];
	int glowa;
	int ogon;
	int rozmiar;
} kolejka;

extern kolejka q[KIER_ILE][MAX_PASOW];

void      enqueue(int kier, int pas, samochod s);
samochod  dequeue(int kier, int pas);
int       kolejka_pusta(int kier, int pas);
int       kolejka_rozmiar_pas(int kier, int pas);
int       kolejka_rozmiar_kier(int kier);
int       wszystkie_puste(void);
samochod  kolejka_peek(int kier, int pas, int i);
void      resetuj_kolejki(void);
