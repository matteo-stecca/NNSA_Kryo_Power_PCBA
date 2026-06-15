/*
 * Utilità di conversione da e verso vari formati di dati
 */

#include "byte_converter.h"

union word_byte
{
  uint16_t  word_var;
  uint8_t	byte_var[2];
};
union word_byte temp_int;

union long_byte
{
    unsigned long long_var;
    unsigned int  word_var[2];
    unsigned char byte_var[4];
};

union long_byte temp_long_byte;

uint16_t char_to_int (uint8_t MsbByte, uint8_t LsbByte)
{
    temp_int.byte_var[MSB] = MsbByte;
    temp_int.byte_var[LSB] = LsbByte;

    return (temp_int.word_var);
}

 uint8_t int_to_char (uint16_t IntValue , uint8_t Idx)
 {
    temp_int.word_var = IntValue;

    if (Idx == MSB) return (temp_int.byte_var[MSB]);
    else            return (temp_int.byte_var[LSB]);
 }

 uint8_t long_to_char (uint32_t LongValue , uint8_t Idx)
 {
    temp_long_byte.long_var = LongValue;

    if      (Idx == L_CHAR_UU) return (temp_long_byte.byte_var[L_CHAR_UU]);
    else if (Idx == L_CHAR_UL) return (temp_long_byte.byte_var[L_CHAR_UL]);
    else if (Idx == L_CHAR_LU) return (temp_long_byte.byte_var[L_CHAR_LU]);
    else if (Idx == L_CHAR_LL) return (temp_long_byte.byte_var[L_CHAR_LL]);
 }
 
 uint32_t char_to_long (uint8_t char_uu, uint8_t char_ul, uint8_t char_lu, uint8_t char_ll)
 {
    temp_long_byte.byte_var[L_CHAR_UU] = char_uu;
    temp_long_byte.byte_var[L_CHAR_UL] = char_ul;
    temp_long_byte.byte_var[L_CHAR_LU] = char_lu;
    temp_long_byte.byte_var[L_CHAR_LL] = char_ll;

    return (temp_long_byte.long_var);
}
 
 