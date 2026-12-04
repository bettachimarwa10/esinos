
#include <stdio.h>
#include <string.h>

#define N 4
#define MAXT 1000

typedef struct { int id, at, bt, pr, rem, ct; } P;

static P init[N] = {
    {1,0,5,2,5,0},
    {2,1,3,1,3,0},
    {3,2,8,3,8,0},
    {4,3,6,2,6,0}
};

static P p[N];
static int g[MAXT], tend;

static int pick(int mode, int t) {
    int best = -1, k, kb = 0;

    for (int i = 0; i < N; i++) {
        if (p[i].rem == 0 || p[i].at > t) continue;

        k = mode == 0 ? p[i].at :
            mode == 1 ? p[i].bt : p[i].pr;

        if (best < 0 || k < kb ||
            (k == kb && p[i].at < p[best].at)) {
            best = i;
            kb = k;
        }
    }
    return best;
}

static void non_preemptif(int mode) {
    int t = 0, done = 0;

    while (done < N && t < MAXT) {
        int i = pick(mode, t);

        if (i < 0) {
            g[t++] = 0;
            continue;
        }

        for (int k = 0; k < p[i].bt && t < MAXT; k++)
            g[t++] = p[i].id;

        p[i].rem = 0;
        p[i].ct = t;
        done++;
    }
    tend = t;
}

static void round_robin(int q) {
    int file[MAXT], h = 0, tl = 0;
    int in[N] = {0}, t = 0, done = 0;

    while (done < N && t < MAXT) {
        for (int i = 0; i < N; i++) {
            if (!in[i] && p[i].at <= t) {
                file[tl++] = i;
                in[i] = 1;
            }
        }

        if (h == tl) {
            g[t++] = 0;
            continue;
        }

        int i = file[h++];
        int run = p[i].rem < q ? p[i].rem : q;

        for (int k = 0; k < run && t < MAXT; k++)
            g[t++] = p[i].id;

        for (int j = 0; j < N; j++) {
            if (!in[j] && p[j].at <= t) {
                file[tl++] = j;
                in[j] = 1;
            }
        }

        p[i].rem -= run;

        if (p[i].rem > 0)
            file[tl++] = i;
        else {
            p[i].ct = t;
            done++;
        }
    }
    tend = t;
}

static void afficher(void) {
    printf("\nGantt :\n|");

    for (int t = 0; t < tend;) {
        int s = t;
        while (t < tend && g[t] == g[s]) t++;

        if (g[s]) printf(" P%d |", g[s]);
        else printf(" Idle |");
    }

    printf("\n0");
    for (int t = 0; t < tend;) {
        int s = t;
        while (t < tend && g[t] == g[s]) t++;
        printf("%5d", t);
    }

    printf("\n\nPID AT BT CT WT TAT\n");

    double sw = 0, st = 0;

    for (int i = 0; i < N; i++) {
        int tat = p[i].ct - p[i].at;
        int wt = tat - p[i].bt;

        printf("P%d  %d  %d  %d  %d  %d\n",
               p[i].id, p[i].at, p[i].bt,
               p[i].ct, wt, tat);

        sw += wt;
        st += tat;
    }

    printf("\nAttente moyenne = %.2f\n", sw / N);
    printf("Sejour moyen = %.2f\n", st / N);
}

int main(void) {
    int c, q;

    while (1) {
        printf("\n1.FCFS 2.SJF 3.Priority 4.RR 0.Quitter > ");

        if (scanf("%d", &c) != 1 || c == 0)
            break;

        if (c < 1 || c > 4)
            continue;

        memcpy(p, init, sizeof p);
        memset(g, 0, sizeof g);
        tend = 0;

        for (int i = 0; i < N; i++)
            p[i].rem = p[i].bt;

        if (c <= 3)
            non_preemptif(c - 1);
        else {
            printf("Quantum ? ");

            if (scanf("%d", &q) != 1)
                break;

            round_robin(q > 0 ? q : 1);
        }

        afficher();
    }

    return 0;
}
