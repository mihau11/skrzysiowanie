#pragma once
#include <stdlib.h>
#include <ncurses.h>
#include <locale.h>

#define MAX_PASOW   10
#define MAX_KOLEJKA 200
#define POLNOC  0
#define POLUDNIE 1
#define WSCHOD  2
#define ZACHOD  3
#define KIER_ILE 4
typedef struct {
	int pp;
	int wz;
	int trwanie;
} faza;
typedef struct {
	int polnoc;
	int poludnie;
	int wschod;
	int zachod;
} _pasy;
extern _pasy pasy;
extern faza fazy[2];
extern const int WYS;
extern const int SZE;
extern const int RZMT;
extern const int czerwony;
extern const int zielony;
extern const unsigned char kraw;
int pasy_kier(int kier);

typedef struct {
    int ziarno;         /* 0 = czas systemowy */
    int prob[KIER_ILE]; /* 0–100, prawdopodobienstwo pojawienia sie pojazdu w % na krok */
} ruch_losowy;
extern ruch_losowy losowy;
