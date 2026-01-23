#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "tF.h"
#include <stdint.h>
#include <float.h>

// //rounding and sigfigs, done such that sigfig count starts after decimal point
// //ex. 12.0000333 is 3 sigfigs
// int round() {

// }
// char* scienceToString(double num, int precision) {
//     bool negative = false;
//     if(num < 0) {
//         negative = true;
//         num = -num;
//     }
//     uint64_t n = (uint64_t) num;
//     double fraction = num - (double)n;

//     char* intPart =  intToString(n);
    
//     char fracStr[31];
//     int l = 0;
//     if(fraction != 0) {
//         while (l < precision) {
//             fraction *= 10.0;
//             int digit = (int)fraction;
//             fracStr[l] = (digit % 10) + '0';
//             fraction -= digit;
//             l++;
//         }
//     }
//     else {
//         fracStr[0] = '0';
//     }
//     fracStr[l+1] = '\0';

//     int totalLen = strlen(intPart) + strlen(fracStr)  + 2 + (negative ? 1 : 0);
//     char* res = (char*)malloc(totalLen);
    
//     char* p = res;
//     if (negative) *p++ = '-';
    
//     strcpy(p, intPart);
//     p += strlen(intPart);
    
//     *p++ = '.';
//     strcpy(p, fracStr);
    
//     free(intPart); 
//     return res;
// }
#include <math.h>
#include <stdint.h>
#include <stdio.h>

static void print_uint_padded(uint64_t x, int width) {
    char buf[32];
    int i = 0;
    do { buf[i++] = (char)('0' + (x % 10)); x /= 10; } while (x);
    while (i < width) buf[i++] = '0';
    while (i--) putchar(buf[i]);
}



// prints like 1.40130e-45 for sigfigs=6
void print_scientific(double num, int sigfigs) {
    if (num < 0) { putchar('-'); num = -num; }

    long double v = (long double)num;         
    int exp10 = (int)floorl(log10l(v));        
    long double m = v / powl(10.0L, exp10);    

    int p = sigfigs - 1;                       
    uint64_t scale = 1;
    for (int i = 0; i < p; i++) scale *= 10;

    uint64_t r = (uint64_t)nearbyintl(m * (long double)scale);

    if (r >= 10 * scale) { r /= 10; exp10++; }

    uint64_t ip = r / scale;        
    uint64_t fp = r % scale;

    putchar((char)('0' + (int)ip));
    putchar('.');
    print_uint_padded(fp, p);      

    putchar('e');
    if (exp10 < 0) { putchar('-'); exp10 = -exp10; }
    // print exp10 without leading zeros
    char eb[16]; int k = 0;
    do { eb[k++] = (char)('0' + (exp10 % 10)); exp10 /= 10; } while (exp10);
    while (k--) putchar(eb[k]);
}


// void scientific(double num, int precision) {
//     double val = 
//     fabs(num);
//     int exp = (int)floor(log10(val));
//     double sci = num/pow(10,exp);
//     sci = rint(sci * pow(10, precision-1))/pow(10, precision-1);
//     //watchout in the future you will fail a test case that makes scientific to 10 by lets say 9.9999999 -> carry over to 10
//     //printf("%f\n",sci);
//     //printf("%se%s%s\n", scienceToString(sci, precision-1), exp < 0 ? "-" : "", intToString(abs(exp)));
//     //printf("exp: %d\n", exp);
//     //printf("sci: %f\n", sci);
    
//     }


int main(int argc, char** argv) {
    //char line[256];
    // if(!fgets(line, sizeof line, stdin)) {
    //     printf("nothing given");
    //     return 1;
    // }
    char* line = NULL;
    if(argc == 2){
        line = argv[1];
    }
    else {
        printf("not supported\n");
        return 1;
    }
    int length = -1;
    length = strlen(line);
    // for(int i = 0; i < 256; i++) {
    //     if(line[i] == 0) {
    //         length = i;
    //         break;
    //     }
    // }
    if(length == -1) {
        printf("bad input/n");
        return 1;
    }
    uint64_t num = 0;
    int n = 0;
    for(int i = length-1; i >= 0; i--) {
        if((int)(line[i]-'0') == 1){
            num += 1ULL << n;
        }
        n+=1;
    }
    // printf("%lld\n", num);

    //if length is 32 then converting a 32-bit IEE 754 Number to decimal
    if(length == 32) {
        uint32_t bits = (uint32_t)num;
        uint32_t sign = bits & 0x80000000;
        sign = (sign >> 31) & 1;
        uint32_t rawExponent = bits & 0x7F800000;
        rawExponent = (rawExponent >> 23) & 0xFF;
        int exponent = (int) rawExponent - 127;
        uint32_t fraction = bits & 0x007FFFFF;  
        // printf("sign is %d\n", sign);
        // printf("exponent is %d\n", exponent);
        // printf("fraction is %d\n", fraction);
        double significand = 1.0 + (double) fraction/pow(2,23);
        // printf("significand is %f\n", significand);
        double finalVal;

        //check for denormal
        //printf("exponent: %d\n", exponent);
        //printf("significand: %f\n", significand);
        if(exponent == -127 && fraction != 0) {
            finalVal = pow(-1, sign) * (significand-1) * pow(2,-126);
        }   
        //check for +/-0
        else if(exponent == -127 && fraction == 0) {
            printf("%s0", sign == 0 ? "+" : "-");
            return 0;
        }
        //check for +/- infinity
        else if(exponent == 128 && fraction == 0) {
            printf("%sinf", sign == 0 ? "" : "-");
            return 0;
        }
        //check for Nan
        else if(exponent == 128 && fraction != 0) {
            printf("NaN");
            return 0;
        }
        else{
            finalVal = pow(-1, sign) * significand * pow(2, exponent);
        }
        //printf("finalValue(pre string conv): %.17e\n\n", finalVal);
        //check for scientific
        if(fabs(finalVal) < pow(10, -10) || fabs(finalVal) > pow(10, 10)) {
            print_scientific(finalVal, 6);
            return 0;
        }
        char* ans = (char*)malloc(sizeof(char)*100);
        ans = doubleToString(finalVal, 6);
        //printf("finalValue(pre string conv): %f\n", finalVal);
        printf("%s", ans);
    }

    if(length == 64) {
        uint64_t bits = (uint64_t)num;
        uint64_t sign = bits & 0x8000000000000000;
        sign = (sign >> 63) & 1;
        uint64_t rawExponent = bits & 0x7FF0000000000000;
        rawExponent = (rawExponent >> 52) & 0x7FF;
        int exponent = (int) rawExponent - 1023;
        uint64_t fraction = bits & 0x000FFFFFFFFFFFFF;  
        // printf("sign is %d\n", sign);
        // printf("exponent is %d\n", exponent);
        // printf("fraction is %d\n", fraction);
        double significand = 1.0 + (double) fraction/pow(2,52);
        // printf("significand is %f\n", significand);
        double finalVal;

        //check for denormal
        //printf("exponent: %d\n", exponent);
        //printf("significand: %f\n", significand);
        if (exponent == -1023 && fraction != 0) {
            // subnormal: value = (-1)^s * fraction * 2^-1074
            finalVal = ldexp((double)fraction, -1074);
            if (sign) finalVal = -finalVal;

            if (fabs(finalVal) < 1e-10 || fabs(finalVal) > 1e10) {
                print_scientific(finalVal, 12);   // keep trailing zeros here if required
            } else {
                printf("%s", doubleToString(finalVal, 12));
            }
            return 0;
        }
        //check for +/-0
        else if(exponent == -1023 && fraction == 0) {
            printf("%s0", sign == 0 ? "+" : "-");
            return 0;
        }
        //check for +/- infinity
        else if(exponent == 1024 && fraction == 0) {
            printf("%sinf", sign == 0 ? "" : "-");
            return 0;
        }
        //check for Nan
        else if(exponent == 1024 && fraction != 0) {
            printf("NaN");
            return 0;
        }
        else{
            finalVal = pow(-1, sign) * significand * pow(2, exponent);
        }
        //printf("finalValue(pre string conv): %.17e\n\n", finalVal);
        //check for scientific
        if(fabs(finalVal) < pow(10, -10) || fabs(finalVal) > pow(10, 10)) {
            //scientific(finalVal, 12);
            return 0;
        }
        char* ans = (char*)malloc(sizeof(char)*100);
        ans = doubleToString(finalVal, 12);
        //printf("finalValue(pre string conv): %f\n", finalVal);
        printf("%s", ans);
    }

    //if length is 64 then converting a 32-bit IEE 754 Number to decimal
    //printf("%s\n", line);
    // printf("the length is %d\n", length);
    return 0;
}

