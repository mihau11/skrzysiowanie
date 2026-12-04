#include "kolejka.h"

kolejka q[KIER_ILE][MAX_PASOW];

void enqueue(int kier, int pas, samochod s) {
	if (q[kier][pas].rozmiar >= MAX_KOLEJKA) return;
	q[kier][pas].dane[q[kier][pas].ogon] = s;
	q[kier][pas].ogon = (q[kier][pas].ogon + 1) % MAX_KOLEJKA;
	q[kier][pas].rozmiar++;
}

samochod dequeue(int kier, int pas) {
	samochod s = q[kier][pas].dane[q[kier][pas].glowa];
	q[kier][pas].glowa = (q[kier][pas].glowa + 1) % MAX_KOLEJKA;
	q[kier][pas].rozmiar--;
	return s;
}

int kolejka_pusta(int kier, int pas) {
	return q[kier][pas].rozmiar == 0;
}

int kolejka_rozmiar_pas(int kier, int pas) {
	return q[kier][pas].rozmiar;
}

int kolejka_rozmiar_kier(int kier) {
	int sum = 0;
	for (int p = 0; p < MAX_PASOW; p++) sum += q[kier][p].rozmiar;
	return sum;
}

void resetuj_kolejki(void) {
	for (int k = 0; k < KIER_ILE; k++)
		for (int p = 0; p < MAX_PASOW; p++)
			q[k][p] = (kolejka){0};
}

samochod kolejka_peek(int kier, int pas, int i) {
	return q[kier][pas].dane[(q[kier][pas].glowa + i) % MAX_KOLEJKA];
}

int wszystkie_puste(void) {
	for (int k = 0; k < KIER_ILE; k++)
		for (int p = 0; p < MAX_PASOW; p++)
			if (q[k][p].rozmiar > 0) return 0;
	return 1;
}
