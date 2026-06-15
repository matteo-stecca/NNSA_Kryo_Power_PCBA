
#include <stdint.h>

#define MSB 1
#define LSB 0

#define L_CHAR_UU   3
#define L_CHAR_UL   2
#define L_CHAR_LU   1
#define L_CHAR_LL   0

uint16_t char_to_int (uint8_t MsbByte, uint8_t LsbByte);
uint8_t int_to_char (uint16_t IntValue , uint8_t Idx);
uint8_t long_to_char (uint32_t LongValue , uint8_t Idx);
uint32_t char_to_long (uint8_t char_uu, uint8_t char_ul, uint8_t char_lu, uint8_t char_ll);
