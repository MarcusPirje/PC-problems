#include <stdio.h>
#include <stdlib.h>
//produs cartezian a n multimi.

float** aloca(int n, int m) {
    float **p = (float**)malloc(n*sizeof(float));
    if (p == NULL) {
        printf("Alocarea dinamica nu a reusit");
        exit(1);
    }
    for (int i = 0; i < n; ++i) {
        p[i] = (float*)malloc(m*sizeof(float));
        if (p[i] == NULL) {
            printf("Alocarea dinamica nu a reusit");
            exit(1);
        }
    }

    return p;
}

int nueste(float b, float* a, int nrelem) {
    for (int i = 0; i < nrelem; ++i)
        if (b == a[i])
            return 0;
    return 1;
}

void citestemultime(float* a, int* nrelem, int m) {
    float b;
    for (int i = 0; i < m; ++i) {
        scanf("%f", &b);
        if (nueste(b, a, *nrelem))
            a[(*nrelem)++] = b;
    }

}

void citeste(float** a, int* nrelem, int n, int m) {
    for (int i = 0; i < n; ++i) {
        printf("\nCiteste multimea A%d: ", i);
        citestemultime(*(a+i), nrelem+i, m);
        printf("\n");
    }
}

void scadenr(int* nrafis, int p, int* nrelem) {
    if (p < 0)
        return;
    *(nrafis+p) = *(nrafis+p)+1;
    if (*(nrafis+p)==*(nrelem+p)) {
        *(nrafis+p) = 0;
        scadenr(nrafis, p-1, nrelem);
    }

}

int enul(int* nrafis, int n) {
    if (n == 1)
        return nrafis[0];
    return nrafis[0]+enul(nrafis+1, n-1);
}

void afiseazapereche(float** a, int n, int p, int* nrafis, int* nrelem) {
    if (n == p) {
        printf("(");
    }
    if (n==0) {
        printf(")\n");
        return;
    }
    printf("%f,", a[p-n][nrafis[p-n]]);
    afiseazapereche(a, n-1, p, nrafis, nrelem);
    //nu e bine -> cu cat scade n, merge in dreapta in vector
}

void produscartezian(float** a, int n, int* nrafis, int *nrelem) {
    afiseazapereche(a, n, n, nrafis, nrelem);
    scadenr(nrafis, n-1, nrelem);
    if (enul(nrafis, n) == 0)
        return;
    produscartezian(a, n, nrafis, nrelem);
}
//verifica pt A=3, B=2, C=2 -> imbunatatire: elem multimilor = siruri de ch.

int main(void) {
    int n, m; //matrice de n pe m, fiecare linie o multime
    printf("Numar multimi n=");
    scanf("%d", &n);
    printf("\nNumar maxim elemente pt. multimi m=");
    scanf("%d", &m);

    float **a = aloca(n, m);
    int* nrelemmultimi = (int*)calloc(n, sizeof(int));
    if (nrelemmultimi == NULL) {
        printf("Alocarea dinamica a esuat!");
        exit(1);
    }
    int* nrafis = (int*)calloc(n, sizeof(int));
    if (nrafis == NULL) {
        printf("Alocarea dinamica a esuat!");
        exit(1);
    }
    // for (int i = 0; i < n; ++i)
    //     printf("%d ", nrelemmultimi[i]);
    citeste(a, nrelemmultimi, n, m);
    // for (int i = 0; i < n; ++i)
        // printf("%d ", nrelemmultimi[i]);
    produscartezian(a, n, nrafis, nrelemmultimi); //cand trimiti acelasi tablou -> daca modific nrafisari se modifica si nrelemmultimi
    //e tot una ca si cum as modifica nrelem, deci tb tablou nou
    // for (int i = 0; i < n; ++i) {
    //     for (int j = 0; j < m; ++j)
    //         printf("%f ", a[i][j]);
    //     printf("\n");
    // }

    return 0;
}
