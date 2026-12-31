#if defined(_WIN32)

# include "./klog_platform.h"

# include <errno.h>
# include <stdlib.h>
# include <string.h>
# include <time.h>

# include <Windows.h>

# include "klog/klog.h"

# include "./klog_debug_util.h"

procid_t klog_platform_get_current_thread_id(
    void
) {
    return GetCurrentThreadId();
}

void klog_platform_mutex_initialize(
    klog_platform_mutex_t* p_mutex
) {
    *p_mutex = CreateMutex(
        NULL,  /* Default security attributes */
        false, /* Not owned upon initialization */
        NULL   /* Unnamed */
    );

    if (*p_mutex == NULL) {
        kdprintf("Failed to create mutex - error: %d\n", GetLastError());
        exit(KLOG_EXIT_CODE);
    }
}

void klog_platform_mutex_deinitialize(
    klog_platform_mutex_t* p_mutex
) {
    CloseHandle(*p_mutex);
}

void klog_platform_mutex_lock(
    klog_platform_mutex_t* p_mutex
) {
    /* INFINITE means to never time out, wait forever */
    DWORD wait_result = WaitForSingleObject(*p_mutex, INFINITE);

    if (wait_result == WAIT_ABANDONED) {
        kdprintf("Waiting for mutex failed with result %d, WAIT_ABANDONED\n", wait_result);
        exit(KLOG_EXIT_CODE);
    }
    if (wait_result == WAIT_TIMEOUT) {
        kdprintf("Waiting for mutex failed with result %d, WAIT_TIMEOUT\n", wait_result);
        exit(KLOG_EXIT_CODE);
    }
    if (wait_result == WAIT_FAILED) {
        kdprintf("Waiting for mutex failed with result %d, WAIT_FAILED - error: %d\n", wait_result, GetLastError());
        exit(KLOG_EXIT_CODE);
    }
}

void klog_platform_mutex_unlock(
    klog_platform_mutex_t* p_mutex
) {
    if (!ReleaseMutex(*p_mutex)) {
        kdprintf("Failed to release mutex - error: %d\n", GetLastError());
        exit(KLOG_EXIT_CODE);
    }
}

void klog_platform_semaphore_initialize(
    klog_platform_semaphore_t* p_semaphore,
    const uint32_t             count_max,
    const uint32_t             count_initial
) {
    *p_semaphore = CreateSemaphore(
        NULL, /* Default security attributes */
        count_initial,
        count_max,
        NULL /* Unnamed */
    );

    if (*p_semaphore == NULL) {
        kdprintf("Failed to create semaphore with max count %u and initial count %u - error: %d\n", count_max, count_initial, GetLastError());
        exit(KLOG_EXIT_CODE);
    }
}

void klog_platform_semaphore_deinitialize(
    klog_platform_semaphore_t* p_semaphore
) {
    CloseHandle(*p_semaphore);
}

void klog_platform_semaphore_wait(
    klog_platform_semaphore_t* p_semaphore
) {
    /* INFINITE means to never time out, wait forever until the semaphore's count is greather than 0 */
    DWORD wait_result = WaitForSingleObject(*p_semaphore, INFINITE);

    if (wait_result == WAIT_ABANDONED) {
        kdprintf("Waiting for semaphore failed with result %d, WAIT_ABANDONED\n", wait_result);
        exit(KLOG_EXIT_CODE);
    }
    if (wait_result == WAIT_TIMEOUT) {
        kdprintf("Waiting for semaphore failed with result %d, WAIT_TIMEOUT\n", wait_result);
        exit(KLOG_EXIT_CODE);
    }
    if (wait_result == WAIT_FAILED) {
        kdprintf("Waiting for semaphore failed with result %d, WAIT_FAILED - error: %d\n", wait_result, GetLastError());
        exit(KLOG_EXIT_CODE);
    }
}

void klog_platform_semaphore_signal(
    klog_platform_semaphore_t* p_semaphore
) {
    /* Increment semaphore count by 1, NULL parameter signifies that we don't care about previous count */
    if (!ReleaseSemaphore(*p_semaphore, 1, NULL)) {
        kdprintf("Failed to release semaphore - error: %d\n", GetLastError());
        exit(KLOG_EXIT_CODE);
    }
}

int klog_platform_semaphore_value_get(
    klog_platform_semaphore_t* p_semaphore
) {
    (void)p_semaphore;
    return 0;
}

void klog_platform_thread_create(
    klog_platform_thread_t* p_thread,
    void* (*                thread_body)(
        void*
    ),
    void*                   p_arg
) {
    (void)p_thread;
    (void)thread_body;
    (void)p_arg;
}

void klog_platform_thread_join(
    klog_platform_thread_t* p_thread,
    void**                  p_ret
) {
    (void)p_thread;
    (void)p_ret;
}

void klog_platform_sleep_usec(
    const uint32_t usec
) {
    (void)usec;
}

const char* klog_platform_get_basename(
    const char* const s_filepath
) {
    /* @todo Check for normal '/' character??? */
    const char* last_separator = strrchr(s_filepath, '\\');

    /* If we haven't found the separator, then we use the full input */
    if (!last_separator) {
        return s_filepath;
    }

    const char* filename       = last_separator + 1; /* The next character after the separator */
    
    return filename;
}

timepoint_t klog_platform_get_current_timepoint(
    void
) {
    /**
     * @brief This was taken from https://stackoverflow.com/questions/10905892/equivalent-of-gettimeofday-for-windows
     * @brief We probably could just sue the SYSTEMTIME field and not have to inoke the time(NULL)
     *      function for the remaining fields of our timepoint structure.
     */
    const uint64_t EPOCH = ((uint64_t)116444736000000000ULL);

    const time_t now = time(NULL);

    SYSTEMTIME system_time;
    FILETIME   file_time;
    uint64_t   time;

    GetSystemTime(&system_time);
    SystemTimeToFileTime(&system_time, &file_time);

    time  = (uint64_t)file_time.dwLowDateTime;
    time += ((uint64_t)file_time.dwHighDateTime) << 32;

    const struct tm* const p_tm = localtime(&now);

    timepoint_t timepoint = {
        (time - EPOCH) / 10000000L,

        system_time.wMilliseconds * 1000,
        p_tm->tm_sec,
        p_tm->tm_min,
        p_tm->tm_hour,
        p_tm->tm_mday,
        p_tm->tm_mon + 1,
        p_tm->tm_year + 1900,

        p_tm->tm_wday + 1,
        p_tm->tm_yday + 1,

        p_tm->tm_isdst
    };

    return timepoint;
}

#else /* defined(_WIN32) */

void klog_platform_windows_translation_unit_filler(
    void
) {}

#endif /* defined(_WIN32) */
