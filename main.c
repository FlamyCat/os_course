#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

unsigned long recursion_limit = 0;

void create_init_file() {
    FILE* file = fopen("a", "r");
    if (file == NULL) {
        perror("Не удалось открыть файл\n");
        exit(-1);
    }

    if (fclose(file)) {
        perror("Не удалось закрыть файл\n");
        exit(-1);
    }
}

bool test_file(const char* path) {
    FILE* file = fopen(path, "r");
    if (file == NULL) {
        return false;
    }

    if (fclose(file)) {
        perror("Не удалось закрыть файл\n");
        exit(-1);
    }

    return true;
}

void create_next_symlink() {
    char name[64] = {0}; // NOLINT(*-magic-numbers)

    sprintf(name, "%lu", ++recursion_limit);

    if (symlink("a", name)) {
        perror("Не удалось создать ссылку\n");
        exit(-1);
    }
}

int main(void) {
    create_and_enter_symlinks_dir();
    create_init_file();

    while (true) {
        create_next_symlink();
        char name[64] = {0}; // NOLINT(*-magic-numbers)

        sprintf(name, "%lu", recursion_limit);

        if (!test_file(name)) {
            printf("Предел рекурсии: %lu\n", recursion_limit);
            break;
        }
    }

    return 0;
}
