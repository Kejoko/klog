#ifndef KLOG_API_INCLUDED
#define KLOG_API_INCLUDED

#if defined(_WIN32)
# if defined(klog_EXPORTS)
#  define KLOG_API __declspec(dllexport)
# else
#  define KLOG_API __declspec(dllimport)
# endif
#else
# define KLOG_API
#endif

#endif /* KLOG_API_INCLUDED */
