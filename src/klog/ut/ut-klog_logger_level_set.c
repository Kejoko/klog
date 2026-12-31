/**
 * @brief Ensure that the logger's level is set accordingly
 *      - Ensure that the logger levels array is updated accordingly
 *      - Ensure that when we log, the message is filtered accordingly
 *          - Log to a tempfile, and ensure the logs with insufficient level are not logged
 */

#include <stdio.h>
#include <stdlib.h>

#include "klog/klog.h"

#include "../klog_state.h"
#include "../klog_handle.h"

#define KLOG_LEVEL_COUNT 7 /* @todo kjk 2026/02/10 Make this accessible everywhere */

int set_levels(
    void
) {
    const uint32_t logger_count_max = 100;
    const uint32_t max_name_length  = 3;
    klog_initialize(logger_count_max, (KlogFormatInfo) { max_name_length, 10, 0, false, false }, NULL, NULL, NULL, NULL);

    for (uint32_t i = 0; i < logger_count_max; ++i) {
        const uint32_t desired_level = i % KLOG_LEVEL_COUNT;

        char* s_name = malloc(max_name_length + 1);
        snprintf(s_name, max_name_length + 1, "%.3d", i);

        const KlogLoggerHandle* p_handle = klog_logger_create(s_name, max_name_length);
        klog_logger_level_set(p_handle, desired_level);

        const uint32_t actual_level = g_klog_state.a_logger_levels[p_handle->value];
        if (actual_level != desired_level) {
            printf("Klog reports logger %d has level of %d instead of %d\n", p_handle->value, actual_level, desired_level);
            return 1;
        }

        free(s_name);
    }

    klog_deinitialize();

    return 0;
}

int log_levels_tempfile(
    void
) {
    const uint32_t     logger_count_max = 100;
    const uint32_t     max_name_length  = 3;
#ifdef _WIN32
    const KlogFileInfo file_info        = { KLOG_LEVEL_TRACE, "C:\\Windows\\Temp\\ut-klog_logger_level_set" };
#else
    const KlogFileInfo file_info        = { KLOG_LEVEL_TRACE, "/tmp/ut-klog_logger_level_set" };   /* @todo kjk 2026/02/11 portable tempfile path for windows and mac */
#endif
    printf("Initializing klog\n");
    klog_initialize(logger_count_max, (KlogFormatInfo) { max_name_length, 10, 0, false, false }, NULL, NULL, &file_info, NULL);
    printf("Initializing klog - done\n");

    const char*             l_names[KLOG_LEVEL_COUNT]   = { "001", "002", "003", "004", "005", "006", "007" };
    const KlogLoggerHandle* a_handles[KLOG_LEVEL_COUNT] = { NULL, NULL, NULL, NULL, NULL, NULL, NULL };

    /* So we can track the filesize and see if it changes as we log things */
    uint32_t file_size_previous = 0;

    /* i acts as the index to the handle, and also as the base accepted level for the handle */
    for (uint32_t i = 0; i < KLOG_LEVEL_COUNT; ++i) {
        printf("Using handle iteration %d\n", i);
        printf("creating logger\n");
        a_handles[i] = klog_logger_create(l_names[i], 3);
        printf("setting level\n");
        klog_logger_level_set(a_handles[i], i);

        /* Ensure that we cannot log something to the tempfile with a level that does not match or equal the base level */
        for (uint32_t i_log_level = 0; i_log_level < KLOG_LEVEL_COUNT; ++i_log_level) {
            printf("attempting to log at level %d\n", i_log_level);
            if (i_log_level == 0) {
                continue; /* Logging with the off level is an error */
            }

            /* Try to log at the current level */
            printf("actually logging\n");
            klog(a_handles[i], i_log_level, "beep");

            /* Get the filesize */
            printf("getting file size\n");
            const uint32_t file_size_current = ftell(g_klog_state.p_file);

            /* If we should not have logged at this level, ensure the size did not change */
            if ((i_log_level > i) && (file_size_current != file_size_previous)) {
                printf("Logging at level %d when the set level is %d should not result in a change in file size\n", i_log_level, i);
                return 1;
            }

            /* If we SHOULD HAVE logged at this level, ensure the size DID change */
            if ((i_log_level <= i) && (file_size_current <= file_size_previous)) {
                printf("Logging at level %d when the set level is %d should result in an increased file size\n", i_log_level, i);
                return 1;
            }

            file_size_previous = file_size_current;
        }
    }

    klog_deinitialize();

    return 0;
}

int noop(
    void
) {
    return 0;
}

int main(
    void
) {
    return set_levels() || log_levels_tempfile() || noop();
}
