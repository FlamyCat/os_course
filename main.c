#include <stdio.h>
#include <math.h>

#define EPS 1e-6

int main() {
    printf("Введите число: ");

    double num;
    scanf("%lf", &num);

    if (num < 0) {
        printf("Число должно быть неотрицательным");
        return 1;
    }

    double res = 2;
    while (1) {
        const double next = 1.0/2.0 * (res + num / res);

        const double fabs1 = fabs(next - res);
        if (fabs1 < EPS) {
            printf("%lf\n", next);
            return 0;
        }

        res = next;
    }
}
