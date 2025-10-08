#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>

// ======================== PLATFORM MACROS ========================

#if defined(_WIN32)
    #define OS_WINDOWS 1
#elif defined(__APPLE__)
    #define OS_MAC 1
#elif defined(__linux__)
    #define OS_LINUX 1
#else
    #error Unknown OS
#endif

// ======================== LOGGING ========================

#define fatal(FMT, ...) do { \
    fprintf(stderr, "[FATAL: %s:%d:%s]: " FMT "\n", __FILE__, __LINE__, __func__, ##__VA_ARGS__); \
    abort(); \
} while (0)

#define warning(FMT, ...) do { \
    printf("[WARNING: %s:%d:%s]: " FMT "\n",  __FILE__, __LINE__, __func__, ##__VA_ARGS__); \
} while (0)

#define trace(FMT, ...) do { \
    printf("[TRACE: %s:%d:%s]: " FMT "\n", __FILE__, __LINE__, __func__, ##__VA_ARGS__); \
} while (0)

// ======================== UTIL MACROS ========================

#define noop() do {} while (0)

#if OS_WINDOWS
    #define bp() __debugbreak()
#else
    #define bp() __builtin_debugtrap()
#endif

#define array_count(ARRAY) (sizeof(ARRAY)/sizeof(ARRAY[0]))

// ======================== ASSERTS ========================

#undef assert
#define assert(cond) do { \
    if (!(cond)) { \
        abort(); \
    } \
} while (0)

#define bassert(EXPR) do { \
    if (!(EXPR)) { \
        bp(); \
        warning("bassert failed: %s", #EXPR); \
    } \
} while (0)

#define bassertf(EXPR, FMT, ...) do { \
    if (!(EXPR)) { \
        bp(); \
        warning("bassertf failed: %s | " FMT, #EXPR, ##__VA_ARGS__); \
    } \
} while (0)

// ======================== STDLIB HEAP ========================

static void *xmalloc(size_t size)
{
    void *ptr = malloc(size);
    if (!ptr) fatal("malloc failed for %zu", size);
    return ptr;
}

static void *xcalloc(size_t size)
{
    void *ptr = calloc(1, size);
    if (!ptr) fatal("calloc failed for %zu", size);
    return ptr;
}

static void *xrealloc(void *data, size_t new_size)
{
    void *new_data = realloc(data, new_size);
    if (!new_data) fatal("realloc failed for %zu", new_size);
    return new_data;
}

// ======================== SIZE MACROS ========================

#define kilobytes(SIZE) (1024ull * (SIZE))
#define megabytes(SIZE) (1024ull * kilobytes(SIZE))
#define gigabytes(SIZE) (1024ull * megabytes(SIZE))
