#ifndef OS_COURSE_UTILS_H
#define OS_COURSE_UTILS_H
#include <sys/types.h>

#include "structs.h"

char get_file_suffix(mode_t mode);
void collect_files(list_long_context* ctx, bool show_all);

// Инициализирует и вычисляет все необходимые ширины
format_widths calculate_format_widths(const list_long_context* ctx);

// Основная функция для вывода в длинном формате
void print_long_format(const list_long_context* ctx, const char* dir_path);

// Строка "total N" перед таблицей при флаге -l
void print_total_blocks(const list_long_context* ctx);

// Функция для сортировки файлов по именам
void sort_file_info(const list_long_context* ctx);

#endif //OS_COURSE_UTILS_H
