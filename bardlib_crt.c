
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#include "bardlib.h"

bool sb_push_char(String_Builder *sb, char ch) {
    if (!sb) {
        return false;
    }

    bool length_too_small = (sb->length + 1) >= sb->capacity;

    bool capacity_cant_grow_more = sb->capacity >= (int64_t)((float)INT64_MAX / 2.f);

    if (capacity_cant_grow_more && length_too_small) {
        return false;
    }

    if (length_too_small) {

        if (sb->capacity >= (int64_t)((float)INT64_MAX / 2.f)) {
            return false;
        }

        char *temp = (char*)realloc(sb->buffer, (uint64_t) sb->capacity * 2u);
        if (!temp) {
            return false;
        }

        sb->buffer = temp;
        sb->capacity = sb->capacity * 2u;
        sb->buffer[sb->capacity-1] = '\0'; // NOTE: questionable?
    }

    sb->buffer[sb->length++] = ch;
    return true;
}
bool sb_push_cstr(String_Builder *sb, char *buffer);
bool sb_push_string(String_Builder *sb, String *s);

bool read_entire_file(const char *in_file_path, int64_t *in_out_buffer_capacity, char* in_out_buffer, int64_t *in_out_file_length) {
    if (!in_file_path || !in_out_buffer) {
        return false;
    }

    FILE *file_handle = fopen(in_file_path, "rb");

    if (!file_handle) {
        goto cleanup;
    }

    if (fseek(file_handle, 0, SEEK_END) != 0) {
        goto cleanup;
    }

    int64_t file_length = 0;
    int64_t file_bytes_read = 0;
    file_bytes_read = ftell(file_handle);

    if (file_bytes_read == -1) {
        goto cleanup;
    } else if (file_bytes_read != -1) {
        file_length = file_bytes_read;
    }

    // file doesn't fit into buffer so increase capacity, NOTE: prone to malicious NOTE2: allocates
    if (file_length > *in_out_buffer_capacity) {
        if (file_length * 2u >= INT64_MAX) {
            goto cleanup;
        }
        char* temp_buffer;
        temp_buffer = (char*)realloc(in_out_buffer, (uint64_t)(file_length * 2u));
        if (!temp_buffer) {
            goto cleanup;
        }
        in_out_buffer = temp_buffer;
        *in_out_buffer_capacity = file_length * 2u;
    }

    if (fseek(file_handle, 0, SEEK_SET) != 0) {
        goto cleanup;
    }

    int64_t bytes_read = (int64_t)fread(in_out_buffer, 1, (uint64_t)file_length, file_handle);
    if (ferror(file_handle) || bytes_read < file_length) {
        goto cleanup;
    }

    in_out_buffer[bytes_read] = '\0';
    *in_out_file_length = bytes_read;
    return true;

    cleanup:
    if (file_handle) {
        (void)fclose(file_handle);
    }
    return false;
}
