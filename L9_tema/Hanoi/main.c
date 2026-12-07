#include <stdio.h>
#include <stdlib.h>
//turnuri din Hanoi
#define N 0x7fffffff
void aloca (double **pT, int n) {
    *pT = (double*)malloc(n*sizeof(double));
    if (*pT == NULL) {
        printf("Alocarea nu a reusit");
        exit(1);
    }
}

//iti trebuie doar o functie pune.
void puneAinB(double *A, double *B, int* pnA, int* pnB) {
    //verificare daca poti
    if (*pnB == 0 || A[(*pnA)-1] < B[(*pnB)-1]) {
        printf("A->B: D=%.2lf \n", A[(*pnA)-1]);
        B[(*pnB)++] = A[--(*pnA)];
        // A[*pnA] = N;
    }
    // else
        // puneinA(A, B, pnA, pnB);
}

void puneBinA(double *B, double *A, int* pnB, int* pnA) {
    //verificare daca poti
    if (*pnA == 0 || B[(*pnB)-1] < A[(*pnA)-1]) {
        printf("B->A: D=%lf \n", B[(*pnB)-1]);
        A[(*pnA)++] = B[--(*pnB)];
        // B[*pnB] = N;
    }
}

void puneBinC(double *B, double *C, int* pnB, int* pnC) {
    //verificare daca poti
    if (*pnC == 0 || B[(*pnB)-1] < C[(*pnC)-1]) {
        printf("B->C: D=%.2lf \n", B[(*pnB)-1]);
        C[(*pnC)++] = B[--(*pnB)];
        // B[*pnB] = N;
    }
}

void puneCinB(double *C, double *B, int* pnC, int* pnB) {
    //verificare daca poti
    if (*pnB == 0 || C[(*pnC)-1] < B[(*pnB)-1]) {
        printf("C->B: D=%.2lf \n", C[(*pnC)-1]);
        B[(*pnB)++] = C[--(*pnC)];
        // C[*pnC] = N;
    }

}

void mutare(double* A, double* B, double* C, int n, int sens) {
    int static nA, nB = 0, nC = 0;
    nA = n - nB - nC;

    if (sens < 0) {
        while ((nC < n && sens == 0) || (nA > 0 && B[nB-1] < A))
            puneAinB(A, B, &nA, &nB);
            puneBinC(B, C, &nB, &nC);

    }
    else if (sens == 1)
}


int main(void) {
    double *A, *B, *C;
    //consideram baza -> primul element al vectorului
    int n; //n = nr turnuri
    scanf("%d", &n);
    aloca(&A, n);
    aloca(&B, n);
    aloca(&C, n);
    for (int i = 0; i < n; ++i) {
        scanf("%lf", A+i);
    }

    mutare(A, B, C, n, 0);
    for (int i = 0; i < n; ++i) {
        printf("%lf ", *(C+i));
    }
    // free(A);
    // free(B);
    // free(C);
    return 0;
}
