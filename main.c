#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

short recursion_limit = 0;

void create_and_enter_symlinks_dir() {
    if (mkdir("symlinks1", 0755) == -1) { // NOLINT(*-magic-numbers)
        if (errno != EEXIST) {
            perror("Не удалось создать директорию symlinks\n");
            exit(-1);
        }
    }

    if (chdir("symlinks1") == -1) {
        perror("Не удалось перейти в директорию symlinks\n");
        exit(-1);
    }
}

void create_init_file() {
    FILE* file = fopen("a", "w");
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
    char prev_name[64] = {0}; // NOLINT(*-magic-numbers)
    char name[64] = {0}; // NOLINT(*-magic-numbers)

    sprintf(prev_name, "%d", recursion_limit++);
    sprintf(name, "%d", recursion_limit);

    if (recursion_limit - 1) {
        if (symlink(prev_name, name)) {
            perror("Не удалось создать ссылку\n");
            exit(-1);
        }
    } else {
        if (symlink("a", name)) {
            perror("Не удалось создать ссылку\n");
            exit(-1);
        }
    }
}

int main(void) {
    create_and_enter_symlinks_dir();
    create_init_file();

    while (true) {
        create_next_symlink();
        char name[64] = {0}; // NOLINT(*-magic-numbers)

        sprintf(name, "%d", recursion_limit);

        if (!test_file(name)) {
            printf("Предел рекурсии: %d\n", recursion_limit - 1);
            break;
        }
    }

    return 0;
}
