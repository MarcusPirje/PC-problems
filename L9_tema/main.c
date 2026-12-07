#include <stdio.h>
#include <time.h>

//l9-3.2
double H(int n, double x) {//ineficient
    if (n == 1)
        return (2*x);
    else if (n == 0)
        return 1;
    return 2*n*H(n-1, x) - 2*(n-1)*H(n-2, x);
}

int main(void) {
    //nerecursiva var.
    int n;
    double H0 = 1, H1, H2, x;
    scanf("%d %lf", &n, &x);
    clock_t start = clock();
    printf("Cu metoda recursiva: %lf\n", H(n, x));
    clock_t end = clock();
    printf("Timp %lf\n", (double)(end-start));
    start = clock();
    H1 = 2*x;
    //calc. H2->H3->H4...->HN
    for (int i = 2; i <= n; ++i) { //merge liniar
        H2 = 2*i*(H1) - 2*(i-1)*H0;
        H0 = H1;
        H1 = H2;
    }


    printf("Cu metoda nerecursiva: %lf\n", H2);
    end = clock();
    printf("Timp %lf", (double)(end-start));
    return 0;
}
