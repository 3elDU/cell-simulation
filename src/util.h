#ifndef UTIL_H
#define UTIL_H

#include <Windows.h>

#define util_clamp(val, min, max) (val > max) ? max : ((val < min) ? min : val)
#define util_random(from, to) from + rand() % (to + 1 - from)

#define assert(expr) \
    if (expr)        \
        ;            \
    else             \
        util_show_error(L"file %s: %d: %s - assert failed for '%s'", __FILE__, __LINE__, __func__, #expr)

void util_shuffle(unsigned *arr, const unsigned length, const unsigned times);
void util_show_error(LPCWSTR format, ...);

float util_max(unsigned int size, float *values);

#endif