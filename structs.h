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

// Контекст для list_long.
// Содержит в себе список файлов в директории для их анализа, выравнивания и печати при выводе таблицы (ls -l)
typedef struct {
    file_info* entries;
    size_t capacity;
    size_t entry_count;
    size_t max_links_column_width;
    int max_size_column_width;
    const char* dir_path;
} list_long_context;

list_long_context init_context(const char* dir_path);
void destroy_context(list_long_context* ctx);
void push_entry(list_long_context* ctx, const file_info* entry);

#endif //OS_COURSE_STRUCTS_H
