#include <assert.h>
#include "vmsys.h"

#undef assert

#ifndef NDEBUG
#define assert(expr)                 \
    do {                             \
        if (!(expr)) {               \
            vm_exit_app();           \
            for (;;) { }             \
        }                            \
    } while (0)
#else
#define assert(expr) ((void)0)
#endif