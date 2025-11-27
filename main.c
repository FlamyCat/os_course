// ReSharper disable CppUseAuto
// ReSharper disable CppVariableCanBeMadeConstexpr
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <sys/stat.h>

#include "structs.h"
#include "utils.h"

bool show_all = false;
bool long_format = false;
const char* dir_path = ".";

void list_short() {
    DIR* dir = opendir(dir_path);
    if (dir == nullptr) {
        perror("opendir");
        exit(EXIT_FAILURE);
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        if (entry->d_name[0] == '.' && !show_all) {
            continue;
        }
        printf("%s", entry->d_name);

        switch (entry->d_type) {
        case DT_DIR:
            printf("/");
            break;
        case DT_LNK:
            printf("@");
            break;
        case DT_FIFO:
            printf("|");
            break;
        case DT_SOCK:
            printf("=");
            break;
        case DT_BLK:
            printf(";");
            break;
        case DT_CHR:
            printf(",");
            break;
        case DT_REG: {
            // Проверка, является ли файл исполняемым
            struct stat stat_buf;
            const int sufficient_size = 4096;
            char full_path[sufficient_size];
            snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
            if (stat(full_path, &stat_buf) == 0) {
                if (stat_buf.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH)) {
                    printf("*");
                }
            }
            break;
        }
        default:
            break;
        }
        printf(" ");
    }

    closedir(dir);

    printf("\n");
}

void list_long() {
    list_long_context ctx = init_context(dir_path);

    collect_files(&ctx, show_all);

    sort_file_info(&ctx);
    print_total_blocks(&ctx);
    print_long_format(&ctx, dir_path);

    destroy_context(&ctx);
}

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

    if (optind < argc) {
        dir_path = argv[optind];
    }

    if (long_format) {
        list_long();
    } else {
        list_short();
    }

    return 0;
}
