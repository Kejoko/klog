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

    kdprintf("Initialized semaphore 0x%p with max count %u and initial count %u\n", *p_semaphore, count_max, count_initial);
}

void klog_platform_semaphore_deinitialize(
    klog_platform_semaphore_t* p_semaphore
) {
    kdprintf("Deinitializing semaphore 0x%p\n", *p_semaphore);
    CloseHandle(*p_semaphore);
}

void klog_platform_semaphore_wait(
    klog_platform_semaphore_t* p_semaphore
) {
    /* INFINITE means to never time out, wait forever until the semaphore's count is greather than 0 */
    kdprintf("Waiting for semaphore 0x%p\n", *p_semaphore);
    DWORD wait_result = WaitForSingleObject(*p_semaphore, INFINITE);

    if (wait_result == WAIT_ABANDONED) {
        kdprintf("Waiting for semaphore 0x%p failed with result %d, WAIT_ABANDONED\n", *p_semaphore, wait_result);
        exit(KLOG_EXIT_CODE);
    }
    if (wait_result == WAIT_TIMEOUT) {
        kdprintf("Waiting for semaphore 0x%p failed with result %d, WAIT_TIMEOUT\n", *p_semaphore, wait_result);
        exit(KLOG_EXIT_CODE);
    }
    if (wait_result == WAIT_FAILED) {
        kdprintf("Waiting for semaphore 0x%p failed with result %d, WAIT_FAILED - error: %d\n", *p_semaphore, wait_result, GetLastError());
        exit(KLOG_EXIT_CODE);
    }
}

void klog_platform_semaphore_signal(
    klog_platform_semaphore_t* p_semaphore
) {
    /* Increment semaphore count by 1, NULL parameter signifies that we don't care about previous count */
    kdprintf("Releasing semaphore 0x%p\n", *p_semaphore);
    if (!ReleaseSemaphore(*p_semaphore, 1, NULL)) {
        kdprintf("Failed to release semaphore 0x%p - error: %d\n", *p_semaphore, GetLastError());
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
    *p_thread = CreateThread(
        NULL, /* Default security attributes */
        0, /* Default stack size */
        thread_body,
        p_arg,
        0, /* Run immediately after thread is created */
        NULL /* No thread identifier */
    );

    if (*p_thread == NULL) {
        kdprintf("Failed to create thread - error: %d\n", GetLastError());
        exit(KLOG_EXIT_CODE);
    }
}

void klog_platform_thread_join(
    klog_platform_thread_t* p_thread,
    void**                  p_ret
) {
    (void)p_ret;
    WaitForSingleObject(*p_thread, INFINITE);
    CloseHandle(*p_thread);
}

void klog_platform_sleep_usec(
    const uint32_t usec
) {
    HANDLE timer = CreateWaitableTimerExW(
        NULL,
        NULL,
        CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
        TIMER_ALL_ACCESS
    );

    if (timer == NULL) {
        kdprintf("Failed to create waitable timer - error: %d\n", GetLastError());
        exit(KLOG_EXIT_CODE);
    }

    /* Negative QuadPart indicates relative time in 100-nanosecond intervals */
    LARGE_INTEGER due_time;
    due_time.QuadPart = -((int64_t)usec * 10);

    SetWaitableTimer(timer, &due_time, 0, NULL, NULL, FALSE);
    WaitForSingleObject(timer, INFINITE);
    CloseHandle(timer);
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
