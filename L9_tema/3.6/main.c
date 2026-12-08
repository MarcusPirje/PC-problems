#include <stdio.h>
#include <stdlib.h>

//generarea submultimilor cu k elem ale unei multimi cu n elemente
void aloca(char ***pM, int n) {
    *pM = (char**)calloc(n, 10);
    if (*pM == NULL) {
        printf("Alocarea dinamica nu a reusit");
        exit(1);
    }
    for (int i = 0; i < n; ++i) {
        *(*pM+i) = (char*)calloc(10, 1);
        if (*(*pM+i) == NULL) {
            printf("Aloc. dinamica nu a reusit");
            exit(1);
        }
    }
}

void initpoz(int* poz_afis, int k) {
    for (int i = 0; i < k; ++i)
        poz_afis[i] = i;
    poz_afis[k-1]--;
}

void citeste(char **M, int n) {
    for (int i = 0; i < n; ++i) {
        printf("Elementul %d: ", i+1);
        scanf(" %s", M[i]);
    }
}

void afiseaza(char** M, int n) {
    for (int i = 0; i < n; ++i) {
        printf("%s\n", *(M+i));
    }
}

void dezaloca(char** M, int n) {
    for (int i = 0; i < n; ++i)
        free(M[i]);
    free(M);
}

int creste(int* poz_afis, int k, int n) {
    if (poz_afis[k-1] < n-1) {
        poz_afis[k-1]++;
        return 1;
    }

    for (int i = k-2; i >= 0; --i) {
        if (poz_afis[i] < poz_afis[i+1] - 1) {
            poz_afis[i]++;
            for (int j = i+1; j<k; ++j)
                poz_afis[j] = poz_afis[j-1]+1;
            return 1;
        }
    }
    return 0;
}

void afiseazasubmultime(char** M, int k, int* poz_afis) {
    if (k < 0) {
        printf("{");
    }
    else {
        afiseazasubmultime(M, k-1, poz_afis); //in loc de k poti modifica poz_afis care il trimiti
        printf("%s%c", M[poz_afis[k]], k>0? ' ': '\0'); //->mai e de lucrat, dar daca incerci sa mergi
        //de la poz_afis[0] -> la k?, fara a mai folosi si k.
    }
}

void submultimik(char** M, int n, int k, int* poz_afis) {
    if (creste(poz_afis, k, n)) {
        afiseazasubmultime(M, k-1, poz_afis);
        printf("}\n");
        submultimik(M, n, k, poz_afis);
    }
}

//multimea va putea contine caractere/cuvinte
int main(void) {
    int n, k;
    printf("Nr. elemente multime: ");
    scanf("%d", &n);
    printf("\nNr. elemente submultimi mai mic ca %d:  ", n);
    scanf("%d", &k);
    char **M;
    int poz_afis[k];
    aloca(&M, n);
    citeste(M, n);
    initpoz(poz_afis, k);
    // afiseaza(M, n);
    submultimik(M, n, k, poz_afis);
    dezaloca(M, n); //face copie sau nu? ->pot dezaloca direct fara a pune &?
    return 0;
}
