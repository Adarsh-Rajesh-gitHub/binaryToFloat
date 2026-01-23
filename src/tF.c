#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "tF.h"
char* stringRev(char* str);
char* intToString(int num);
char* floatToString(float num, int precision);

// int main(void) {
//     char* res = intToString(1000);
//     printf("%s\n", res);
//     return 0;
// }

char* stringRev(char* str) {
    int length = strlen(str);
    char* res = (char*)malloc(sizeof(char)*(length+1));
    for(int i = length-1; i >= 0; i--) {
        res[i] = str[length-i-1];
    }
    return res;
}

char* intToString(int num) {
    int numChar = 0;
    while(num >= pow(10, numChar)) {
        numChar+=1;
    }
    // printf("%d\n", numChar);
    char* res = (char*)malloc(sizeof(char)*(numChar));
    res[numChar-1] = '\0';
    int boundary = numChar;
    for(int i = 0; i < boundary; i++) {
        int digit = num % 10;
        res[i] = digit + '0';
        num/=10;
    }
    return stringRev(res);
}

//
char* floatToString(float num, int precision) {
    bool negative = false;
    if(num < 0) {
        negative = true;
        num = -num;
    }
    int n = (int) num;
    float fraction = num - (float) n;

    char* intPart =  intToString(n);
    
    char fracStr[precision + 1];
    fracStr[precision] = 0;

    for (int i = 0; i < precision; i++) {
        fraction *= 10;
        int digit = (int)fraction;
        fracStr[i] = digit + '0';
        fraction -= digit;
    }
    fracStr[precision] = '\0';

    int totalLen = strlen(intPart) + precision + 2 + (negative ? 1 : 0);
    char* res = (char*)malloc(totalLen);
    
    char* p = res;
    if (negative) *p++ = '-';
    
    strcpy(p, intPart);
    p += strlen(intPart);
    
    *p++ = '.';
    strcpy(p, fracStr);
    
    free(intPart); 
    return res;
}



