#include "./klog_format.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* @todo Do we actually need this unistd.h include for linux?? Should be wrapped by platform layer */
/* #include <unistd.h> */

#include "klog/klog.h"

#include "./klog_constants.h"
#include "./klog_debug_util.h"
#include "./klog_platform.h"

char* klog_format_filename(
    const KlogFileInfo* const p_klog_file_info,
    void* (* const            alloc_cb)(
        size_t size
    ),
    void (*                   free_cb)(
        void*
    )
) {
    if (p_klog_file_info == NULL) {
        kdprintf("Not initializing output file\n");
        return NULL;
    }

    const timepoint_t timepoint = klog_platform_get_current_timepoint();

    /* This is a null terminated string with all whitespace removed */
    const char* const s_sanitized_prefix = klog_format_file_name_prefix(p_klog_file_info->s_filename_prefix, alloc_cb);

    /* Filename's are formatted like: <prefix>_YYYYMMDD_HHMMSS_SSSS.log */
    /* Extra chars                  : 00+     123456789                 */
    /*                                10+              0123456789       */
    /*                                20+                        012345 */
    const size_t prefix_length        = strlen(s_sanitized_prefix) + 1; /* +1 for null terminator */
    const size_t full_filename_length = prefix_length + 25 + 1;         /* +1 for null terminator */
    char* const  full_filename        = alloc_cb(full_filename_length);
    snprintf(
        full_filename,
        full_filename_length,
        "%s_%.4d%.2d%.2d_%.2d%.2d%.2d_%.4d.log",
        s_sanitized_prefix, /* %s expects a null terminated string */
        timepoint.year,
        timepoint.month,
        timepoint.day_month,
        timepoint.hour,
        timepoint.minute,
        timepoint.second,
        timepoint.microsecond / 1000
    );

    free_cb((char*)s_sanitized_prefix);

    if (full_filename == NULL) {
        kdprintf("The resulting formatted filename is NULL for some reason\n");
        exit(KLOG_EXIT_CODE);
    }

    return full_filename;
}

size_t klog_format_prefix_length_get(
    const bool   use_thread_id,
    const bool   use_timestamp,
    const size_t logger_name_length_max,
    const bool   use_color,
    const size_t source_length_max
) {
    size_t total = 0;

    if (use_thread_id) {
        total += 7 + 1; /* 7 digit id + space */
    }
    if (use_timestamp) {
        total += G_klog_time_string_length + 1; /* 19 digit timestamp + space */
    }
    total += logger_name_length_max + 2 + 1;     /* logger name + brackets + space */
    total += G_klog_level_string_length + 2 + 1; /* level + brackets + space */
    if (use_color) {
        total += 9;
    }
    if (source_length_max > 0) {
        total += source_length_max + 2 + 1 + 4 + 1; /* filename + brackets + colon + line + space */
    }

    total += 1; /* Null terminator */

    return total;
}

void klog_format_logger_name(
    const char* const s_name,
    const size_t      name_unformatted_length,
    char*             b_output,
    const size_t      max_length
) {
    if (s_name == NULL) {
        kdprintf("Trying to format logger name, but the provided name is NULL\n");
        exit(KLOG_EXIT_CODE);
    }

    if (name_unformatted_length <= 0) {
        kdprintf("Trying to format logger name, but the length of the provided name is 0\n");
        exit(KLOG_EXIT_CODE);
    }

    if (b_output == NULL) {
        kdprintf("Trying to format logger name, but the provided output buffer is NULL\n");
        exit(KLOG_EXIT_CODE);
    }

    memset(b_output, ' ', max_length);

    const size_t length_actual = max_length < name_unformatted_length ? max_length : name_unformatted_length;

    for (size_t i_char = 0; i_char < length_actual; ++i_char) {
        char       curr_char     = s_name[i_char];
        const bool is_whitespace = (curr_char == '\n')
            || (curr_char == '\t')
            || (curr_char == ' ')
            || (curr_char == '\r')
            || (curr_char == '\b')
            || (curr_char == '\0');
        if (is_whitespace) {
            curr_char = '_';
        }

        b_output[i_char] = curr_char;
    }
}

const char* klog_format_file_name_prefix(
    const char* const s_name,
    void* (* const    alloc_cb)(
        size_t size
    )
) {
    /* @todo kjk 2026/02/12 Should we be doing anything to sanitize filepaths for windows vs linux? Convert "/" to "\\" and vice versa?? */

    const size_t length   = strlen(s_name);
    char*        b_output = alloc_cb(length + 1);
    memset(b_output, 0, length + 1);

    klog_format_logger_name(s_name, length, b_output, length);

    return b_output;
}

KlogString klog_format_message_prefix(
    char*                   s_prefix,
    const uint32_t* const   p_thread_id,
    const KlogString* const p_time,
    const KlogString* const p_name,
    const KlogString* const p_level,
    const KlogString* const p_source_location
) {
    /*         "0062503 043:08:14:31:933041 [ABC   ] [debug] [ft-klog_ba:  35] " */
    /*          |                           |        |       |                   */
    /* 00+      12345678|                   |        |       |                   */
    /* 00+              123456789           |        |       |                   */
    /* 10+                       0123456789 |        |       |                   */
    /* 20+                                 0|        |       |                   */
    /* 00+                                  123456789|       |                   */
    /* 00+                                           12345678|                   */

    /* @todo should we use our prefix_length_get function here? */
    /* @todo should we memset to 0 at the front here instead of the end of klog_log? */

    size_t size_total = 1;
    if (p_thread_id) {
        size_total = size_total + 8;
    }
    if (p_time && p_time->length) {
        size_total = size_total + p_time->length + 1;
    }
    if (p_name && p_name->length) {
        size_total = size_total + p_name->length + 3;
    }
    if (p_level && p_level->length) {
        size_total = size_total + p_level->length + 3;
    }
    if (p_source_location && p_source_location->length) {
        size_total = size_total + p_source_location->length + 3;
    }

    if (!s_prefix) {
        kdprintf("Trying to format prefix while providing a NULL buffer\n");
        exit(KLOG_EXIT_CODE);
    }

    /* We add 1 to the current_segment_size given to snprintf for the null char */
    size_t write_offset = 0;
    if (p_thread_id) {
        const size_t current_segment_size = 8;
        snprintf(&(s_prefix[write_offset]), current_segment_size + 1, "%.7d ", *p_thread_id);
        write_offset = write_offset + current_segment_size;
    }
    if (p_time && p_time->length) {
        const size_t current_segment_size = p_time->length + 1;
        snprintf(&(s_prefix[write_offset]), current_segment_size + 1, "%.*s ", (int32_t)p_time->length, p_time->s);
        write_offset = write_offset + current_segment_size;
    }
    if (p_name && p_name->length) {
        const size_t current_segment_size = p_name->length + 3;
        snprintf(&(s_prefix[write_offset]), current_segment_size + 1, "[%.*s] ", (int32_t)p_name->length, p_name->s);
        write_offset = write_offset + current_segment_size;
    }
    if (p_level && p_level->length) {
        const size_t current_segment_size = p_level->length + 3;
        snprintf(&(s_prefix[write_offset]), current_segment_size + 1, "[%.*s] ", (int32_t)p_level->length, p_level->s);
        write_offset = write_offset + p_level->length + 3;
    }
    if (p_source_location && p_source_location->length) {
        const size_t current_segment_size = p_source_location->length + 3;
        snprintf(&(s_prefix[write_offset]), current_segment_size + 1, "[%.*s] ", (int32_t)p_source_location->length, p_source_location->s);
        write_offset = write_offset + p_source_location->length + 3;
    }

    /* Set the final byte to the null terminator */
    s_prefix[size_total - 1] = '\0';

    return (KlogString) { size_total, s_prefix };
}

size_t klog_format_input_message(
    char* const       b_output,
    const size_t      size_output,
    const char* const s_format,
    va_list           p_args
) {
    if (size_output == 0) {
        kdprintf("Trying to format input message with an input buffer of size 0, must be at least 1 byte\n");
        exit(KLOG_EXIT_CODE);
    }

    va_list p_args_copy;
    va_copy(p_args_copy, p_args);

    const int32_t desired_length   = vsnprintf(b_output, size_output, s_format, p_args_copy) + 1;
    const size_t  resulting_length = (size_t)desired_length < size_output ? (size_t)desired_length : size_output;

    va_end(p_args_copy);

    return resulting_length;
}

KlogString klog_format_time(
    char* s_time
) {
    if (!s_time) {
        kdprintf("Trying to format time while providing a NULL buffer\n");
        exit(KLOG_EXIT_CODE);
    }

    const timepoint_t timepoint = klog_platform_get_current_timepoint();

    /* Time prefix: DDD:HH:MM:SS:SSSSSS */
    /* Length: 00+  123456789           */
    /*         10+           0123456789 */
    snprintf(
        s_time,
        G_klog_time_string_length + 1,
        "%.3d:%.2d:%.2d:%.2d:%.6d",
        timepoint.day_year,
        timepoint.hour,
        timepoint.minute,
        timepoint.second,
        timepoint.microsecond
    );

    KlogString packed_time = { G_klog_time_string_length, s_time };
    return packed_time;
}

KlogString klog_format_source_location(
    char*             s_source_location,
    const size_t      filename_size_max,
    const char* const s_filepath,
    const uint32_t    line_number
) {
    if (filename_size_max == 0) {
        return (KlogString) { 0, NULL };
    }

    if (!s_source_location) {
        kdprintf("Trying to format source location while providing a NULL buffer\n");
        exit(KLOG_EXIT_CODE);
    }

    kdprintf("Formatting source location with\n");
    kdprintf("  s_source_location: %p\n", s_source_location);
    kdprintf("  filename_size_max: %zu\n", filename_size_max);
    kdprintf("  s_filepath       : %p = \"%s\"\n", (void*)s_filepath, s_filepath);
    kdprintf("  line_number      : %u\n", line_number);

    /* filename, +1 for colon, +4 for line_number */
    const size_t size_total = filename_size_max + 1 + 4;
    kdprintf("Total filename size in bytes: %zu\n", size_total);

    /* / * Initialize with spaces, so the filename is padded correctly * / */
    kdprintf("Setting final character, at index %d, to space\n", size_total);
    memset(s_source_location, ' ', size_total);

    kdprintf("Getting basename from filepath \"%s\"\n", s_filepath);
    const char* const s_filename             = klog_platform_get_basename(s_filepath);
    kdprintf("Basename from filepath is \"%s\"\n", s_filename);
    const size_t      filename_size_original = strlen(s_filename);
    kdprintf("File basename size is %zu bytes\n", filename_size_original);

    const size_t filename_size_copy = filename_size_max < filename_size_original ? filename_size_max : filename_size_original;
    memcpy(s_source_location, s_filename, filename_size_copy);

    /* Format the remainder after the filename has been populated */
    /* We pass 6 to snprintf because 1 for colon, 4 for line number digits, 1 for null char */
    const uint32_t line_number_adjusted = line_number <= 9999 ? line_number : 9999;
    snprintf(s_source_location + filename_size_max, 6, ":%4d", line_number_adjusted);

    /* We are not reporting the null terminator in our length */
    const KlogString packed_source_location = { size_total, s_source_location };

    return packed_source_location;
}
