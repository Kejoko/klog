/**
 * @file c_version.c
 * @brief An example executable to dislay the current version of C with Klog.
 */

#include "klog/klog.h"

int main(
    void
) {
    KlogFormatInfo  format_info  = { 4, 100, 0, false, false };
    KlogConsoleInfo console_info = { KLOG_LEVEL_TRACE, true };
    klog_initialize(3, format_info, NULL, &console_info, NULL, NULL);

    const KlogLoggerHandle* p_handle = klog_logger_create("klog", 4);
    klog_logger_level_set(p_handle, KLOG_LEVEL_TRACE);

#ifdef __STDC_VERSION__
    klog_info(p_handle, "C Standard: %ld ", __STDC_VERSION__);
    if (__STDC_VERSION__ == 202311L)
        klog_info(p_handle, "  (C23)");
    else if (__STDC_VERSION__ == 201710L)
        klog_info(p_handle, "  (C17)");
    else if (__STDC_VERSION__ == 201112L)
        klog_info(p_handle, "  (C11)");
    else if (__STDC_VERSION__ == 199901L)
        klog_info(p_handle, "  (C99)");
    else
        klog_info(p_handle, "\n");
#else
    klog_info(p_handle, "No C Standard preprocessor definition (__STDC_VERSION__)");
    klog_info(p_handle, "  (C89/C90)");
#endif

#if defined(__clang__)
    klog_info(p_handle, "Compiler: Clang %d.%d.%d", __clang_major__, __clang_minor__, __clang_patchlevel__);
#elif defined(__GNUC__)
    klog_info(p_handle, "Compiler: GCC %d.%d.%d", __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__);
#elif defined(_MSC_VER)
    klog_info(p_handle, "Compiler: MSVC %d", _MSC_VER);
#else
    klog_info(p_handle, "Compiler: Unknown");
#endif

    klog_deinitialize();

    return 0;
}
