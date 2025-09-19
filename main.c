#include <stdio.h>
#include <math.h>

#define EPS 1e-6

bool try_parse(const char* envp, double *result) {
    const int read = sscanf(envp, "argument=%lf", result);

    if (read != 1) {
        return false;
    }

    return true;
}

bool get_arg_value(const char** envp, double *value) {
    for (; *envp; envp++) {
        double res;
        const bool parsed_successfully = try_parse(*envp, &res);

        if (parsed_successfully) {
            *value = res;
            return true;
        }
    }

    return false;
}

int main(const int argc, const char *argv[], const char *envp[]) {
    double num;
    const bool found_value = get_arg_value(envp, &num);

    if (!found_value) {
        printf("Аргумент (\"argument\") не задан в переменных среды или имеет некорректное значение");
        return 1;
    }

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
