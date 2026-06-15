
#ifndef UTIL_H_
#define UTIL_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void util_memset(char *s, const char val, int len);
void util_memcopy ( char *buf1, char *buf2, const int len );

#ifdef __cplusplus
}
#endif

#endif
