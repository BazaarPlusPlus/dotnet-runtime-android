#pragma once
#include <stdarg.h>
enum { ANDROID_LOG_DEBUG = 3, ANDROID_LOG_INFO = 4, ANDROID_LOG_ERROR = 6, ANDROID_LOG_FATAL = 7 };
static inline int __android_log_vprint(int priority, const char* tag, const char* format, va_list args) { return 0; }
static inline int __android_log_print(int priority, const char* tag, const char* format, ...) { return 0; }
