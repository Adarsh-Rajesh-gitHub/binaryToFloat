#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>


 uint64_t pow10_u64(int k) {
    uint64_t p = 1;
    for (int i = 0; i < k; i++) p *= 10ULL;
    return p;
}

 int bitlengtb_u128(unsigned __int128 x) {
    int n = 0;
    while (x) { x >>= 1; n++; }
    return n; 
}

 void print_bits_u64(uint64_t x, int nbits) {
    for (int i = nbits - 1; i >= 0; i--) {
        putchar(((x >> i) & 1ULL) ? '1' : '0');
    }
}

//  void decparse(const char *s, bool *neg, uint64_t *N, uint64_t *D) {
//     *neg = false;
//     if (*s == '-') { *neg = true; s++; }
//     else if (*s == '+') { s++; }

//     uint64_t integerPart = 0;
//     while (*s && *s != '.') {
//         integerPart = integerPart * 10 + (uint64_t)(*s - '0');
//         s++;
//     }

// //     uint64_t fp = 0;
// //     int k = 0;
// //     if (*s == '.') {
// //         s++;
// //         while (*s) {
// //             fp = fp * 10 + (uint64_t)(*s - '0');
// //             k++;
// //             s++;
// //         }
// //     }

//     uint64_t denom = pow10_u64(k);
//     uint64_t numer = integerPart * denom + fp;

//     *N = numer;
//     *D = denom;
// }

//converts it first into workable number
static void parse_decimal_u128(const char *s, bool *neg,unsigned __int128 *N, unsigned __int128 *D) {
    //walk along memory from pointers till some sign
    *neg = false;
    if (*s=='-') {
         *neg=true; 
         s++; 
    }
    else if (*s=='+') s++;

    unsigned __int128 integerPart = 0;
    unsigned __int128 fp = 0;
    unsigned __int128 denom = 1;

    while (*s && *s!='.' && *s!='e' && *s!='E') {
        integerPart = integerPart*10 + (unsigned)(*s - '0');
        s++;
    }

    if (*s=='.') {
        s++;
        while (*s && *s!='e' && *s!='E') {
            fp = fp*10 + (unsigned)(*s - '0');
            denom *= 10;
            s++;
        }
    }
    //account for scientific notation
    int exp10 = 0;
    if (*s=='e' || *s=='E') {
        s++;
        int esign = 1;
        if (*s=='-') { esign = -1; s++; }
        else if (*s=='+') s++;
        while (*s) {
            exp10 = exp10*10 + (int)(*s - '0');
            s++;
        }
        exp10 *= esign;
    }

    unsigned __int128 numer = integerPart*denom + fp;

    if (exp10 > 0) {
        while (exp10--) numer *= 10;
    } else if (exp10 < 0) {
        while (exp10++) denom *= 10;
    }

    *N = numer;
    *D = denom;
}

//cll this from the Conv.c
 void decimal_Ieee(const char *s, bool is_double, uint64_t *out_bits) {
    bool neg;
    unsigned __int128 N, D;
    parse_decimal_u128(s, &neg, &N, &D);

    if (N == 0) {
        if (is_double) *out_bits = (neg ? (1ULL<<63) : 0ULL);
        else *out_bits = (neg ? (1ULL<<31) : 0ULL);
        return;
    }

    int p   = is_double ? 52 : 23;
    int eb  = is_double ? 11 : 8;
    int bias= is_double ? 1023 : 127;
    uint64_t exp_all_ones = (1ULL<<eb) - 1ULL;

    int bitLenNum = bitlen_u128(N);
    int bitLenDen = bitlen_u128(D);
    int e = (bitLenNum - 1) - (bitLenDen - 1);

    while (true) {
        unsigned __int128 left = (e >= 0) ? (D << e) : D;
        unsigned __int128 right = (e >= 0) ? (D << (e+1)) : D;
        if (e < 0) {
            unsigned __int128 Np = N << (-e);
            if (Np < D) e--;
            else if (Np >= (D<<1)) e++;
            else break;
        } else {
            if (N < left) e--;
            else if (N >= right) e++;
            else break;
        }
    }

    unsigned __int128 numer2 = N;
    unsigned __int128 denom2 = D;
    if (e >= 0) denom2 = D << e;
    else        numer2 = N << (-e);


    unsigned __int128 rem = numer2 - denom2;
    unsigned __int128 frac = 0;
    for (int i = 0; i < p; i++) {
        rem <<= 1;
        frac <<= 1;
        if (rem >= denom2) { rem -= denom2; frac |= 1; }
    }
    rem <<= 1;
    int guard = 0;
    if (rem >= denom2) { rem -= denom2; guard = 1; }
    rem <<= 1;
    int roundb = 0;
    if (rem >= denom2) { rem -= denom2; roundb = 1; }

    int stickBit = (rem != 0);

    if (guard && (roundb || stickBit || (frac & 1))) {
        frac += 1;
        if (frac == ((unsigned __int128)1 << p)) {
            frac = 0;
            e += 1;
        }
    }

    int E = e + bias;
    if (is_double) {
        uint64_t bits = 0;
        bits |= (neg ? (1ULL<<63) : 0ULL);
        bits |= ((uint64_t)E & 0x7FFULL) << 52;
        bits |= (uint64_t)frac & 0xFFFFFFFFFFFFFULL;
        *out_bits = bits;
    } else {
        uint64_t bits = 0;
        bits |= (neg ? (1ULL<<31) : 0ULL);
        bits |= ((uint64_t)E & 0xFFULL) << 23;
        bits |= (uint64_t)frac & 0x7FFFFFULL;
        *out_bits = bits;
    }
}

