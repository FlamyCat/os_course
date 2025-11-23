// ReSharper disable CppUseAuto
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

bool show_all = false;
bool long_format = false;

void print_help(void) {
    printf("Использование: ls [-a] [-l] [файл/директория]\n");
}

int main(const int argc, char* argv[]) {
    int opt;

    while ((opt = getopt(argc, argv, "al")) != -1) {
        switch (opt) {
        case 'a':
            show_all = true;
            break;
        case 'l':
            long_format = true;
            break;
        case 'h':
            print_help();
            return 0;
        case '?':
            print_help();
            exit(EXIT_FAILURE);
        default:
            printf("Неизвестная опция: %c\n", opt);
            exit(EXIT_FAILURE);
        }
    }

    const char* dir_path = ".";
    if (optind < argc) {
        dir_path = argv[optind];
    }

    return 0;
}
