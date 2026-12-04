#include "scenariusz.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static int parsuj_kier(const char *s) {
	if (s[0] == 'N' || s[0] == 'n') return POLNOC;
	if (s[0] == 'S' || s[0] == 's') return POLUDNIE;
	if (s[0] == 'E' || s[0] == 'e') return WSCHOD;
	if (s[0] == 'W' || s[0] == 'w') return ZACHOD;
	return -1;
}

static int cmp_zdarz(const void *a, const void *b) {
	return ((zdarzenie*)a)->krok - ((zdarzenie*)b)->krok;
}

int wczytaj_scenariusz(const char *sciezka, scenariusz *out) {
	FILE *f = fopen(sciezka, "r");
	if (!f) return -1;

	out->zdarzenia = NULL;
	out->ile = 0;
	int pojemnosc = 16;
	out->zdarzenia = malloc(pojemnosc * sizeof(zdarzenie));
	if (!out->zdarzenia) { fclose(f); return -2; }

	char linia[256];
	int bledy = 0;

	while (fgets(linia, sizeof linia, f)) {
		char *p = linia;
		while (*p == ' ' || *p == '\t') p++;
		if (*p == '#' || *p == '\n' || *p == '\r' || *p == '\0') continue;

		int krok;
		char kier_str[16];
		int pas = 0;
		int pola = sscanf(p, "%d %15s %d", &krok, kier_str, &pas);

		if (pola < 2)                          { bledy++; continue; }
		int kier = parsuj_kier(kier_str);
		if (kier < 0)                          { bledy++; continue; }
		if (krok < 0)                          { bledy++; continue; }
		if (pas < 0 || pas >= MAX_PASOW)       { bledy++; continue; }

		if (out->ile >= pojemnosc) {
			pojemnosc *= 2;
			zdarzenie *tmp = realloc(out->zdarzenia, pojemnosc * sizeof(zdarzenie));
			if (!tmp) { fclose(f); return -2; }
			out->zdarzenia = tmp;
		}
		out->zdarzenia[out->ile].krok = krok;
		out->zdarzenia[out->ile].kier = kier;
		out->zdarzenia[out->ile].pas  = pas;
		out->ile++;
	}

	fclose(f);
	qsort(out->zdarzenia, out->ile, sizeof(zdarzenie), cmp_zdarz);
	return bledy;
}

void zwolnij_scenariusz(scenariusz *s) {
	free(s->zdarzenia);
	s->zdarzenia = NULL;
	s->ile = 0;
}
