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

int scientific(double num, int precision) {
    double val = fabs(num);
    int exp = (int)floor(log10(val));
    double sci = num/pow(10,exp);
    sci = rint(sci * pow(10, precision-1))/pow(10, precision-1);
    //watchout in the future you will fail a test case that makes scientific to 10 by lets say 9.9999999 -> carry over to 10
    //printf("%f\n",sci);
    printf("%se%s%s\n", doubleToString(sci, precision), exp < 0 ? "-" : "", intToString(abs(exp)));
    //printf("exp: %d\n", exp);
    //printf("sci: %f\n", sci);
    
}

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
            scientific(finalVal, 6);
            return 0;
        }
        char* ans = (char*)malloc(sizeof(char)*100);
        ans = doubleToString(finalVal, 6);
        //printf("finalValue(pre string conv): %f\n", finalVal);
        printf("%s", ans);
    }

    if(length == 64) {
        uint64_t sign = num & 0x8000000000000000;
        sign = (sign >> 63) & 1;
        uint64_t exponent = num & 0x7FF0000000000000;
        exponent = (exponent >> 52) & 0x7FF;
        exponent-=1023;
        uint64_t fraction = num & 0x000FFFFFFFFFFFFF;
        //printf("sign is %ld\n", sign);
        // printf("exponent is %ld\n", exponent);
        // printf("fraction is %ld\n", fraction);
        double significand = 1.0 + (double) fraction/pow(2,52);
        // printf("significand is %f\n", significand);
        double finalVal = pow(-1, sign) * significand * pow(2, exponent);
        char* ans = (char*)malloc(sizeof(char)*100);
        ans = doubleToString(finalVal, 12);
        printf("finalVal: %s", ans);
    }


    //if length is 64 then converting a 32-bit IEE 754 Number to decimal
    //printf("%s\n", line);
    // printf("the length is %d\n", length);
    return 0;
}

