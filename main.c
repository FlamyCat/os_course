#include <stdio.h>
#include <math.h>

#define EPS 1e-9

int main(const int argc, const char* argv[]) {
    if (argc < 2) {
        printf("Число не передано");
        return 1;
    }

    double num;
    const int read = sscanf(argv[1], "%lf", &num);
    if (read != 1) {
        printf("Аргумент не является числом");
        return 1;
    }

    if (num < 0) {
        printf("Число должно быть неотрицательным");
        return 1;
    }

    double res = 2;
    while (1) {
        const double next = 1.0 / 2.0 * (res + num / res);

        const double fabs1 = fabs(next - res);
        if (fabs1 < EPS) {
            printf("%lf\n", next);
            return 0;
        }

        res = next;
    }
}
