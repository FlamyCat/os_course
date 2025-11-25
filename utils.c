#include "utils.h"

#include <dirent.h>
#include <grp.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/sysmacros.h>

char get_file_suffix(const mode_t mode) {
    if (S_ISDIR(mode)) {
        return '/';
    }
    if (S_ISLNK(mode)) {
        return '@';
    }
    if (S_ISFIFO(mode)) {
        return '|';
    }
    if (S_ISSOCK(mode)) {
        return '=';
    }
    if (S_ISBLK(mode) || S_ISCHR(mode)) {
        return '%';
    }
    if (S_ISREG(mode) && mode & (S_IXUSR | S_IXGRP | S_IXOTH)) {
        return '*';
    }

    return '\0';
}

// Функция собирает в контекст ctx информацию о файлах в директории.
void collect_files(list_long_context* ctx, const bool show_all) {
    DIR* dir = opendir(ctx->dir_path);
    if (dir == nullptr) {
        perror("opendir");
        exit(EXIT_FAILURE);
    }

    struct dirent* entry;
    char full_path[PATH_MAX];

    while ((entry = readdir(dir)) != nullptr) {
        if (entry->d_name[0] == '.' && !show_all) {
            continue;
        }

        file_info info;
        strncpy(info.name, entry->d_name, sizeof(info.name) - 1);
        info.name[sizeof(info.name) - 1] = '\0';

        if (snprintf(full_path, sizeof(full_path), "%s/%s", ctx->dir_path, entry->d_name) >= (int)sizeof(full_path)) {
            fprintf(stderr, "Слишком длинный путь для %s\n", entry->d_name);
            closedir(dir);
            exit(EXIT_FAILURE);
        }

        if (stat(full_path, &info.status) != 0) {
            perror("stat");
            closedir(dir);
            exit(EXIT_FAILURE);
        }

        info.suffix = get_file_suffix(info.status.st_mode);

        push_entry(ctx, &info);
    }

    closedir(dir);
}

static size_t count_digits(unsigned long num) {
    if (num == 0) {
        return 1;
    }

    size_t count = 0;
    while (num > 0) {
        num /= 10;
        count++;
    }
    return count;
}

#define MAX(a, b) (((a) > (b)) ? (a) : (b))

void update_format_widths(format_widths* widths, const file_info* entry) {
    const struct stat* sb = &entry->status;

    widths->nlink_length = MAX(widths->nlink_length, count_digits(sb->st_nlink));

    if (S_ISBLK(sb->st_mode) || S_ISCHR(sb->st_mode)) {
        widths->major_length = MAX(widths->major_length, count_digits(major(sb->st_rdev)));
        widths->minor_length = MAX(widths->minor_length, count_digits(minor(sb->st_rdev)));

        if (S_ISBLK(sb->st_mode)) {
            widths->has_block_special = true;
        }
        if (S_ISCHR(sb->st_mode)) {
            widths->has_char_special = true;
        }
    } else {
        widths->size_length = MAX(widths->size_length, count_digits(sb->st_size));
    }

    const struct passwd* pw = getpwuid(sb->st_uid);
    const struct group* gr = getgrgid(sb->st_gid);

    if (pw != nullptr) {
        widths->owner_length = MAX(widths->owner_length, strlen(pw->pw_name));
    }
    if (gr != nullptr) {
        widths->group_length = MAX(widths->group_length, strlen(gr->gr_name));
    }
}

format_widths calculate_format_widths(const list_long_context* ctx) {
    format_widths widths = {0};

    for (size_t i = 0; i < ctx->entry_count; i++) {
        update_format_widths(&widths, &ctx->entries[i]);
    }

    return widths;
}
