#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "tF.h"
#include <stdint.h>

char* stringRev(char* str);
char* intToString(int num);
char* doubleToString(double num, int precision);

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
    res[length] = '\0';
    return res;
}

char* intToString(int num) {
    if(num == 0) {
        char* res = malloc(2);
        res[0] = '0';
        res[1] = '\0';
        return res;
    }
    
    int numChar = 0;
    int temp = num;
    while(temp > 0) {
        numChar+=1;
        temp/=10;
    }
    // printf("%d\n", numChar);
    char* res = (char*)malloc(sizeof(char)*(numChar+1));
    res[numChar] = '\0';
    int boundary = numChar;
    for(int i = 0; i < boundary; i++) {
        int digit = num % 10;
        res[i] = digit + '0';
        num/=10;
    }
    return stringRev(res);
}

//
char* doubleToString(double num, int precision) {
    bool negative = false;
    if(num < 0) {
        negative = true;
        num = -num;
    }
    uint64_t n = (uint64_t) num;
    double fraction = num - (double)n;

    char* intPart =  intToString(n);
    
    char fracStr[31];
    int j = 0;
    int l = 0;
    bool apeared = false;
    if(fraction != 0) {
        while(l < 30) {
            fraction *= 10;
            if(apeared || (int)fraction != 0) {
                apeared = true;
                j+=1;
            }
            int digit = (int)fraction;
            fracStr[l] = digit + '0';
            fraction -= digit;
            if(j == precision) break;
            l+=1;
        }
        if(l == 30) l-=1;
        fracStr[l+1] = '\0';

        while(l >= 0 && fracStr[l] == '0') {
            l-=1;
        }
        fracStr[l+1] = '\0';
    }
    else {
        fracStr[0] = '0';
        fracStr[1] = '\0';
    }
    int totalLen = strlen(intPart) + strlen(fracStr)  + 2 + (negative ? 1 : 0);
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

//



