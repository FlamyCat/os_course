#ifndef OS_COURSE_STRUCTS_H
#define OS_COURSE_STRUCTS_H
#include <stddef.h>

#include <sys/stat.h>

// Информация о файле
typedef struct {
    char name[256];
    struct stat status;
    char suffix; // Суффикс для типа (/ * @ и т.д.)
} file_info;

typedef struct {
    size_t owner_length;
    size_t group_length;
    off_t filesize;
    nlink_t hard_links;
    dev_t device_major;
    dev_t device_minor;
} file_stat_max;

// Контекст для list_long.
// Содержит в себе список файлов в директории для их анализа, выравнивания и печати при выводе таблицы (ls -l)
typedef struct {
    file_info* entries;
    size_t capacity;
    size_t entry_count;
    file_stat_max max_stats;
    const char* dir_path;
} list_long_context;

list_long_context init_context(const char* dir_path);
void destroy_context(list_long_context* ctx);
void push_entry(list_long_context* ctx, const file_info* entry);

typedef struct {
    size_t nlink_length;
    size_t owner_length;
    size_t group_length;
    size_t size_length;
    size_t major_length;
    size_t minor_length;
    bool has_block_special; // Есть ли блочные устройства
    bool has_char_special;  // Есть ли символьные устройства
} format_widths;

#endif //OS_COURSE_STRUCTS_H
