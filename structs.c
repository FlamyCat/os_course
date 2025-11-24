#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "structs.h"

list_long_context init_context(const char* dir_path) {
    const list_long_context ctx = {
        .entries = nullptr,
        .entry_count = 0,
        .max_links_column_width = 0,
        .max_size_column_width = 0,
        .dir_path = dir_path,
        .capacity = 0
    };

    return ctx;
}

void destroy_context(list_long_context* ctx) {
    if (ctx->entries) {
        free(ctx->entries);
        ctx->entries = nullptr;
    }
}

constexpr int default_capacity = 16;

void push_entry(list_long_context* ctx, const file_info* entry) {
    if (ctx->entry_count >= ctx->capacity) {
        const size_t new_capacity = ctx->capacity == 0 ? default_capacity : ctx->capacity * 2;
        file_info* new_entries = realloc(ctx->entries, new_capacity * sizeof(file_info));
        if (new_entries == NULL) {
            perror("realloc");
            destroy_context(ctx);
            exit(EXIT_FAILURE);
        }
        ctx->entries = new_entries;
        ctx->capacity = new_capacity;
    }
    ctx->entries[ctx->entry_count] = *entry;
    ctx->entry_count++;
}
