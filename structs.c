#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <pwd.h>
#include <grp.h>
#include <sys/sysmacros.h>

#include "structs.h"

list_long_context init_context(const char* dir_path) {
    const list_long_context ctx = {
        .entries = nullptr,
        .entry_count = 0,
        .dir_path = dir_path,
        .capacity = 0,
        .max_stats = {0}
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

void update_max_stats(list_long_context* ctx, const file_info* entry) {
    const struct passwd* user_info = getpwuid(entry->status.st_uid);
    const struct group* group_info = getgrgid(entry->status.st_gid);

    const size_t owner_len = user_info
                           ? strlen(user_info->pw_name)
                           : snprintf(nullptr, 0, "%u", entry->status.st_uid);

    const size_t group_len = group_info
                           ? strlen(group_info->gr_name)
                           : snprintf(nullptr, 0, "%u", entry->status.st_gid);

    if (owner_len > ctx->max_stats.owner_length) {
        ctx->max_stats.owner_length = owner_len;
    }
    if (group_len > ctx->max_stats.group_length) {
        ctx->max_stats.group_length = group_len;
    }

    if (entry->status.st_size > ctx->max_stats.filesize) {
        ctx->max_stats.filesize = entry->status.st_size;
    }
    if (entry->status.st_nlink > ctx->max_stats.hard_links) {
        ctx->max_stats.hard_links = entry->status.st_nlink;
    }

    if (S_ISBLK(entry->status.st_mode) || S_ISCHR(entry->status.st_mode)) {
        const dev_t major_num = major(entry->status.st_rdev);
        const dev_t minor_num = minor(entry->status.st_rdev);
        if (major_num > ctx->max_stats.device_major) {
            ctx->max_stats.device_major = major_num;
        }
        if (minor_num > ctx->max_stats.device_minor) {
            ctx->max_stats.device_minor = minor_num;
        }
    }
}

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
    update_max_stats(ctx, entry);
}
