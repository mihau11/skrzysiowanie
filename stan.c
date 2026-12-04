#include "stan.h"
#include "kolejka.h"
#include <stdio.h>
#include <stdlib.h>

int zapisz_stan(const char *sciezka, stan_symulacji *s, scenariusz *scen) {
    FILE *f = fopen(sciezka, "w");
    if (!f) return -1;

    fprintf(f, "%d %d %d %d %d\n",
        s->krok, s->faza_i, s->faza_stop, s->nast, s->auto_id);
    fprintf(f, "%d %lld %d %d %d %d\n",
        s->stat.obsluzonych, s->stat.suma_czekania,
        s->stat.max_kolejka[0], s->stat.max_kolejka[1],
        s->stat.max_kolejka[2], s->stat.max_kolejka[3]);
    fprintf(f, "%d %d %d %d\n",
        s->stat.obsluzonych_kier[0], s->stat.obsluzonych_kier[1],
        s->stat.obsluzonych_kier[2], s->stat.obsluzonych_kier[3]);

    /* pozostale zdarzenia scenariusza */
    int ile = scen->ile - s->nast;
    fprintf(f, "%d\n", ile);
    for (int i = s->nast; i < scen->ile; i++)
        fprintf(f, "%d %d %d\n",
            scen->zdarzenia[i].krok,
            scen->zdarzenia[i].kier,
            scen->zdarzenia[i].pas);

    /* kolejki */
    for (int k = 0; k < KIER_ILE; k++) {
        for (int p = 0; p < MAX_PASOW; p++) {
            int n = kolejka_rozmiar_pas(k, p);
            if (n == 0) continue;
            fprintf(f, "Q %d %d %d\n", k, p, n);
            for (int i = 0; i < n; i++) {
                samochod sc = kolejka_peek(k, p, i);
                fprintf(f, "%d %d %d %d\n",
                    sc.id, sc.kier, sc.pas, sc.narodziny);
            }
        }
    }

    fclose(f);
    return 0;
}

int wczytaj_stan(const char *sciezka, stan_symulacji *s, scenariusz *scen) {
    FILE *f = fopen(sciezka, "r");
    if (!f) return -1;

    if (fscanf(f, "%d %d %d %d %d",
            &s->krok, &s->faza_i, &s->faza_stop, &s->nast, &s->auto_id) != 5)
        { fclose(f); return -2; }
    if (fscanf(f, "%d %lld %d %d %d %d",
            &s->stat.obsluzonych, &s->stat.suma_czekania,
            &s->stat.max_kolejka[0], &s->stat.max_kolejka[1],
            &s->stat.max_kolejka[2], &s->stat.max_kolejka[3]) != 6)
        { fclose(f); return -2; }
    if (fscanf(f, "%d %d %d %d",
            &s->stat.obsluzonych_kier[0], &s->stat.obsluzonych_kier[1],
            &s->stat.obsluzonych_kier[2], &s->stat.obsluzonych_kier[3]) != 4)
        { fclose(f); return -2; }

    /* wczytaj pozostale zdarzenia */
    int ile;
    if (fscanf(f, "%d", &ile) != 1) { fclose(f); return -2; }
    zwolnij_scenariusz(scen);
    scen->zdarzenia = NULL; scen->ile = 0;
    if (ile > 0) {
        scen->zdarzenia = malloc((size_t)ile * sizeof(zdarzenie));
        if (!scen->zdarzenia) { fclose(f); return -3; }
        scen->ile = ile;
        for (int i = 0; i < ile; i++) {
            if (fscanf(f, "%d %d %d",
                    &scen->zdarzenia[i].krok,
                    &scen->zdarzenia[i].kier,
                    &scen->zdarzenia[i].pas) != 3)
                { fclose(f); return -2; }
        }
    }
    s->nast = 0; /* wczytane zdarzenia to juz tylko te pozostale */

    /* przywroc kolejki */
    resetuj_kolejki();
    int k, p, n;
    char tag[8];
    while (fscanf(f, "%7s %d %d %d", tag, &k, &p, &n) == 4) {
        for (int i = 0; i < n; i++) {
            samochod sc;
            if (fscanf(f, "%d %d %d %d",
                    &sc.id, &sc.kier, &sc.pas, &sc.narodziny) != 4)
                { fclose(f); return -2; }
            enqueue(k, p, sc);
        }
    }

    fclose(f);
    return 0;
}
