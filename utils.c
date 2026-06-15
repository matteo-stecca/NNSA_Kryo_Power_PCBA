
#include "utils.h"

void util_memset(char *s, const char val, int len)
{
  while(len--) { 
      *s = val;
      s++;
  }
}

void util_memcopy ( char *buf1, char *buf2, const int len ) 
{
    for (int cnt = 0; cnt < len; cnt++) {
        // loop copia
        buf1[cnt] = buf2[cnt];
    }

}