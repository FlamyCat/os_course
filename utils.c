#include "utils.h"

#include <dirent.h>
#include <grp.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <sys/stat.h>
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

        if (lstat(full_path, &info.status) != 0) {
            perror("stat");
            closedir(dir);
            exit(EXIT_FAILURE);
        }

        info.suffix = get_file_suffix(info.status.st_mode);

        push_entry(ctx, &info);
    }

    closedir(dir);
}

size_t count_digits(unsigned long num) {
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

char get_file_type(const mode_t mode) {
    switch (mode & S_IFMT) {
        case S_IFREG:
            return '-'; // обычный файл
        case S_IFDIR:
            return 'd'; // директория
        case S_IFLNK:
            return 'l'; // символическая ссылка
        case S_IFIFO:
            return 'p'; // FIFO/pipe
        case S_IFSOCK:
            return 's'; // сокет
        case S_IFCHR:
            return 'c'; // символьное устройство
        case S_IFBLK:
            return 'b'; // блочное устройство
        default:
            return '?'; // неизвестный тип
    }
}

void print_permissions(const mode_t mode) {
    char permissions[11];

    // Первый символ — тип файла
    permissions[0] = get_file_type(mode);

    // Владелец
    permissions[1] = mode & S_IRUSR ? 'r' : '-';
    permissions[2] = mode & S_IWUSR ? 'w' : '-';
    if (mode & S_ISUID) {
        permissions[3] = mode & S_IXUSR ? 's' : 'S';
    } else {
        permissions[3] = mode & S_IXUSR ? 'x' : '-';
    }

    // Группа
    permissions[4] = mode & S_IRGRP ? 'r' : '-';
    permissions[5] = mode & S_IWGRP ? 'w' : '-';
    if (mode & S_ISGID) {
        permissions[6] = mode & S_IXGRP ? 's' : 'S';
    } else {
        permissions[6] = mode & S_IXGRP ? 'x' : '-';
    }

    // Остальные
    permissions[7] = mode & S_IROTH ? 'r' : '-';
    permissions[8] = mode & S_IWOTH ? 'w' : '-';
    if (mode & S_ISVTX) {
        permissions[9] = mode & S_IXOTH ? 't' : 'T';
    } else {
        permissions[9] = mode & S_IXOTH ? 'x' : '-';
    }

    permissions[10] = '\0';
    printf("%s", permissions);
}

// Вывод одной строки таблицы
void print_long_line(const file_info* entry, const format_widths* widths, const char* dir_path) {
    const struct stat* entry_status = &entry->status;

    const struct passwd* owner_info = getpwuid(entry_status->st_uid);
    const struct group* group_info = getgrgid(entry_status->st_gid);

    const char* owner_name = owner_info != nullptr ? owner_info->pw_name : "unknown";
    const char* group_name = group_info != nullptr ? group_info->gr_name : "unknown";

    print_permissions(entry_status->st_mode);

    // Жесткие ссылки
    printf(" %*lu", (int)widths->nlink_length, (unsigned long)entry_status->st_nlink);

    // Владелец и группа
    printf(" %-*s", (int)widths->owner_length, owner_name);
    printf(" %-*s", (int)widths->group_length, group_name);

    size_t total_size_width = widths->size_length;

    // NOLINTNEXTLINE(*-implicit-bool-conversion)
    if (widths->has_block_special || widths->has_char_special) {
        const size_t device_width = widths->major_length + widths->minor_length + 2; // "major, minor"
        total_size_width = MAX(total_size_width, device_width);
    }

    // Размер или устройство
    if (S_ISBLK(entry_status->st_mode) || S_ISCHR(entry_status->st_mode)) {
        // Для устройств выводим major, minor
        printf(
            " %*lu, %*lu",
            (int)widths->major_length,
            (unsigned long)major(entry_status->st_rdev),
            (int)widths->minor_length,
            (unsigned long)minor(entry_status->st_rdev)
        );

        const size_t device_actual_width = widths->major_length + widths->minor_length + 2;
        if (device_actual_width < total_size_width) {
            printf("%*c", (int)(total_size_width - device_actual_width), ' ');
        }
    } else {
        // Для обычных файлов — размер
        printf(" %*lu", (int)total_size_width, (unsigned long)entry_status->st_size);
    }

    // Время модификации
    char time_buf[64];
    const struct tm* tm_info = localtime(&entry_status->st_mtime);
    const time_t current_time = time(nullptr);

    // ReSharper disable once CppVariableCanBeMadeConstexpr
    // Примерное количество дней в половине года
    const int days_in_year_half = 6 * 30 * 24 * 60 * 60;

    // Если файл был модифицирован больше полугода назад, выводим год
    if (current_time - entry_status->st_mtime > days_in_year_half) {
        strftime(time_buf, sizeof(time_buf), "%b %e  %Y", tm_info);
    } else {
        // И время в противном случае
        strftime(time_buf, sizeof(time_buf), "%b %e %H:%M", tm_info);
    }
    printf(" %s", time_buf);

    // Имя файла и суффикс/цель ссылки
    printf(" %s", entry->name);

    if (S_ISLNK(entry_status->st_mode)) {
        char link_target[PATH_MAX];
        char full_path[PATH_MAX];
        char target_path[PATH_MAX];

        if (dir_path) {
            snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->name);
        } else {
            snprintf(full_path, sizeof(full_path), "%s", entry->name);
        }

        const ssize_t len = readlink(full_path, link_target, sizeof(link_target) - 1);
        if (len != -1) {
            link_target[len] = '\0';
            printf(" -> %s", link_target);

            if (link_target[0] == '/') {
                snprintf(target_path, sizeof(target_path), "%s", link_target);
            } else {
                if (dir_path) {
                    snprintf(target_path, sizeof(target_path), "%s/%s", dir_path, link_target);
                } else {
                    snprintf(target_path, sizeof(target_path), "%s", link_target);
                }
            }

            // Суффикс для файла-цели
            struct stat target_stat;
            if (stat(target_path, &target_stat) == 0) {
                const char suffix = get_file_suffix(target_stat.st_mode);
                if (suffix != '\0') {
                    printf("%c", suffix);
                }
            }
        }
    } else if (entry->suffix != '\0') {
        printf("%c", entry->suffix);
    }

    printf("\n");
}

void print_long_format(const list_long_context* ctx, const char* dir_path) {
    if (ctx == nullptr || ctx->entries == nullptr || ctx->entry_count == 0) {
        return;
    }

    const format_widths widths = calculate_format_widths(ctx);

    for (size_t i = 0; i < ctx->entry_count; i++) {
        print_long_line(&ctx->entries[i], &widths, dir_path);
    }
}

void print_total_blocks(const list_long_context* ctx) {
    if (ctx == nullptr || ctx->entries == nullptr || ctx->entry_count == 0) {
        return;
    }

    blkcnt_t total_blocks = 0;

    for (size_t i = 0; i < ctx->entry_count; i++) {
        total_blocks += ctx->entries[i].status.st_blocks;
    }

    printf("total %lu\n", (unsigned long)(total_blocks / 2));
}

int compare_file_info(const void* a, const void* b) { // NOLINT(*-easily-swappable-parameters)
    const file_info* file_a = a;
    const file_info* file_b = b;

    return strcmp(file_a->name, file_b->name);
}

void sort_file_info(const list_long_context* ctx) {
    if (ctx == nullptr || ctx->entries == nullptr || ctx->entry_count < 2) {
        return;
    }

    qsort(ctx->entries, ctx->entry_count, sizeof(file_info), compare_file_info);
}
