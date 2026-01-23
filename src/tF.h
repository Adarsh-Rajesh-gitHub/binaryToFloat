#ifndef TF_H
#define TF_H

#include <stdbool.h>
#include <stdint.h>

char* doubleToString(double num, int precision);
char* intToString(int num);
char* stringRev(char* str);

void dec_to_ieee_bits(const char *s, bool is64, uint64_t *out_bits);
void print_bits_u64(uint64_t x, int width);

#endif