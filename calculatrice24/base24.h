#ifndef BASE24_H
#define BASE24_H

#include <stddef.h>

typedef enum {
    B24_OK = 0,
    B24_ERR_EMPTY,
    B24_ERR_INVALID_CHAR,
    B24_ERR_OVERFLOW
} b24_status;

b24_status b24_to_ll(const char* str, long long* out);

b24_status ll_to_b24(long long value, char* buf, size_t size);

#endif
