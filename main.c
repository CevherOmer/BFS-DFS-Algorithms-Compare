#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void red() { printf("\033[1;31m"); }
void green() { printf("\033[1;32m"); }
void yellow() { printf("\033[1;33m"); }
void reset() { printf("\033[0m"); }

struct dugum {
    int deger;
    struct dugum* sol;
    struct dugum* sag;
    int yukseklik;
};

struct dugum* yeniDugum(int deger) {
    struct dugum* dugum = (struct dugum*)malloc(sizeof(struct dugum));
    dugum->deger = deger;
    dugum->sol = NULL;
    dugum->sag = NULL;
    dugum->yukseklik = 1;
    return dugum;
}

int yukseklik(struct dugum* dugum) {
    if (dugum == NULL) return 0;
    return dugum->yukseklik;
}

int max(int a, int b) { return (a > b) ? a : b; }

int dengeFaktoru(struct dugum* dugum) {
    if (dugum == NULL) return 0;
    return yukseklik(dugum->sol) - yukseklik(dugum->sag);
}

struct dugum* solaDondur(struct dugum* y) {
    struct dugum* x = y->sag;
    struct dugum* T2 = x->sol;
    x->sol = y;
    y->sag = T2;
    y->yukseklik = max(yukseklik(y->sol), yukseklik(y->sag)) + 1;
    x->yukseklik = max(yukseklik(x->sol), yukseklik(x->sag)) + 1;
    return x;
}

struct dugum* sagaDondur(struct dugum* x) {
    struct dugum* y = x->sol;
    struct dugum* T2 = y->sag;
    y->sag = x;
    x->sol = T2;
    x->yukseklik = max(yukseklik(x->sol), yukseklik(x->sag)) + 1;
    y->yukseklik = max(yukseklik(y->sol), yukseklik(y->sag)) + 1;
    return y;
}

struct dugum* insert(struct dugum* dugum, int deger) {
    if (dugum == NULL) return yeniDugum(deger);

    if (deger < dugum->deger)
        dugum->sol = insert(dugum->sol, deger);
    else if (deger > dugum->deger)
        dugum->sag = insert(dugum->sag, deger);
    else {
        int m = rand() % 2;
        if (m == 1) dugum->sag = insert(dugum->sag, deger);
        else dugum->sol = insert(dugum->sol, deger);
    }

    dugum->yukseklik = 1 + max(yukseklik(dugum->sol), yukseklik(dugum->sag));
    int denge = dengeFaktoru(dugum);

    if (denge > 1 && deger < dugum->sol->deger) return sagaDondur(dugum);
    if (denge < -1 && deger > dugum->sag->deger) return solaDondur(dugum);
    if (denge > 1 && deger > dugum->sol->deger) {
        dugum->sol = solaDondur(dugum->sol);
        return sagaDondur(dugum);
    }
    if (denge < -1 && deger < dugum->sag->deger) {
        dugum->sag = sagaDondur(dugum->sag);
        return solaDondur(dugum);
    }

    return dugum;
}

void dfsalg(struct dugum* dugum) {
    if (dugum == NULL) return;
    printf("%d ", dugum->deger);
    dfsalg(dugum->sol);
    dfsalg(dugum->sag);
}

void bfsalg(struct dugum* kok) {
    if (kok == NULL) return;
    struct dugum** kuyruk = (struct dugum**)malloc(sizeof(struct dugum*));
    int on = 0, arka = 0;
    kuyruk[arka++] = kok;

    while (on < arka) {
        struct dugum* dugum = kuyruk[on++];
        printf("%d ", dugum->deger);
        if (dugum->sol != NULL) {
            kuyruk = (struct dugum**)realloc(kuyruk, (arka + 1) * sizeof(struct dugum*));
            kuyruk[arka++] = dugum->sol;
        }
        if (dugum->sag != NULL) {
            kuyruk = (struct dugum**)realloc(kuyruk, (arka + 1) * sizeof(struct dugum*));
            kuyruk[arka++] = dugum->sag;
        }
    }
    free(kuyruk);
}

int main() {
    clock_t baslangic11, bitis11, baslangic12, bitis12;
    clock_t baslangic21, bitis21, baslangic22, bitis22;
    clock_t baslangic31, bitis31, baslangic32, bitis32;
    clock_t baslangic41, bitis41, baslangic42, bitis42;
    double zamanFarki11, zamanFarki12, zamanFarki21, zamanFarki22;
    double zamanFarki31, zamanFarki32, zamanFarki41, zamanFarki42;

    struct dugum *kok1 = NULL, *kok2 = NULL, *kok3 = NULL, *kok4 = NULL;
    int dizi1[50], dizi2[100], dizi3[150], dizi4[500]; // dizi4 switch dışına alındı
    int i, j, k = 6;

    srand(time(NULL));
    for (i = 0; i < 150; i++) {
        if (i < 50) { dizi1[i] = rand() % 100 + 1; kok1 = insert(kok1, dizi1[i]); }
        if (i < 100) { dizi2[i] = rand() % 100 + 1; kok2 = insert(kok2, dizi2[i]); }
        dizi3[i] = rand() % 100 + 1; kok3 = insert(kok3, dizi3[i]);
    }

    while (k != 5) {
        printf("\n\nSelect an operation...\n");
        printf("1-) Compare BFS and DFS on 50 elements.\n");
        printf("2-) Compare BFS and DFS on 100 elements.\n");
        printf("3-) Compare BFS and DFS on 150 elements.\n");
        printf("4-) Compare BFS and DFS on custom-sized array.\n");
        printf("5-) Exit...\n");
        scanf("%d", &k);

        switch (k) {
            case 1:
                green(); printf("                                     50 Elements Array\n"); reset();
                red(); printf("BFS: "); reset();
                baslangic11 = clock(); bfsalg(kok1); bitis11 = clock(); printf("\n\n");
                red(); printf("DFS: "); reset();
                baslangic12 = clock(); dfsalg(kok1); bitis12 = clock(); printf("\n");
                zamanFarki11 = (double)(bitis11 - baslangic11) / CLOCKS_PER_SEC;
                zamanFarki12 = (double)(bitis12 - baslangic12) / CLOCKS_PER_SEC;
                yellow();
                printf("\nBFS time for 50 elements: %f sec\n", zamanFarki11);
                printf("DFS time for 50 elements: %f sec\n", zamanFarki12);
                reset();
                break;

            case 2:
                green(); printf("                                     100 Elements Array\n"); reset();
                red(); printf("BFS: "); reset();
                baslangic21 = clock(); bfsalg(kok2); bitis21 = clock(); printf("\n\n");
                red(); printf("DFS: "); reset();
                baslangic22 = clock(); dfsalg(kok2); bitis22 = clock(); printf("\n");
                zamanFarki21 = (double)(bitis21 - baslangic21) / CLOCKS_PER_SEC;
                zamanFarki22 = (double)(bitis22 - baslangic22) / CLOCKS_PER_SEC;
                yellow();
                printf("\nBFS time for 100 elements: %f sec\n", zamanFarki21);
                printf("DFS time for 100 elements: %f sec\n", zamanFarki22);
                reset();
                break;

            case 3:
                green(); printf("                                     150 Elements Array\n"); reset();
                red(); printf("BFS: "); reset();
                baslangic31 = clock(); bfsalg(kok3); bitis31 = clock(); printf("\n\n");
                red(); printf("DFS: "); reset();
                baslangic32 = clock(); dfsalg(kok3); bitis32 = clock(); printf("\n");
                zamanFarki31 = (double)(bitis31 - baslangic31) / CLOCKS_PER_SEC;
                zamanFarki32 = (double)(bitis32 - baslangic32) / CLOCKS_PER_SEC;
                yellow();
                printf("\nBFS time for 150 elements: %f sec\n", zamanFarki31);
                printf("DFS time for 150 elements: %f sec\n", zamanFarki32);
                reset();
                break;

            case 4:
                printf("Enter array size (MAX 500): ");
                scanf("%d", &j);
                if (j > 500) { printf("Maximum size is 500!\n"); break; }
                for (i = 0; i < j; i++) {
                    dizi4[i] = rand() % 100 + 1;
                    kok4 = insert(kok4, dizi4[i]);
                }
                green(); printf("                               %d Elements Array\n", j); reset();
                red(); printf("BFS: "); reset();
                baslangic41 = clock(); bfsalg(kok4); bitis41 = clock(); printf("\n\n");
                red(); printf("DFS: "); reset();
                baslangic42 = clock(); dfsalg(kok4); bitis42 = clock(); printf("\n\n");
                zamanFarki41 = (double)(bitis41 - baslangic41) / CLOCKS_PER_SEC;
                zamanFarki42 = (double)(bitis42 - baslangic42) / CLOCKS_PER_SEC;
                yellow();
                printf("\nBFS time for %d elements: %f sec\n", j, zamanFarki41);
                printf("DFS time for %d elements: %f sec\n", j, zamanFarki42);
                reset();
                break;

            case 5:
                break;

            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}
