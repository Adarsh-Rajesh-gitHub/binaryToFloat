#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

int main(int argc, char** argv) {
    char line[256];
    if(!fgets(line, sizeof line, stdin)) {
        printf("nothing given");
        return 0;
    }
    line[strcspn(line, "\n")] = 0;
    bool makeNeg = false;
    int length = -1;
    for(int i = 0; i < 256; i++) {
        if(line[i] == 0) {
            length = i;
            break;
        }
    }
    if(length == -1) printf("bad input/n");
    char* input = (char*)malloc(sizeof(char)*length);
    long long num = 0;
    int n = 0;
    for(int i = length-1; i >= 0; i--) {
       // input[i] = line[i];
        if((int)(line[i]-'0') == 1){
            num += 1 << n;
        }
        n+=1;
    }
    printf("%lld\n", num);
    //change to a number
    //if length is 32 then converting a 32-bit IEE 754 Number to decimal
    if(length == 32) {
        int sign = num & 0x80000000;
        sign = (sign >> 31) & 1;
        int exponent = num & 0x7F800000;
        exponent = (exponent >> 23) & 0xFF;
        exponent-=127;
        int fraction = num & 0x007FFFFF;
        printf("sign is %d\n", sign);
        printf("exponent is %d\n", exponent);
        printf("fraction is %d\n", fraction);
        float significand = 1.0 + (float) fraction/pow(2,23);
        printf("significand is %f\n", significand);
        float finalVal = pow(-1, sign) * significand * pow(2, exponent);
        int powerTen = 9;
        int i = 0;
        int j = 0;
        char* ans = (char*)malloc(sizeof(char)*100);
        while(i < 50) {
            if(finalVal < pow(10, powerTen)) {
                powerTen-=1;
            }
            else {
                ans[j] = finalVal % pow(10, powerTen) + '0';
                finalVal = finalVal - pw
                j+=1;
            }
            i+=1;
        }




        char firstNum = finalVal%10;
        printf("first char:  %c\n", firstNum);
        //char* final = (char*) finalVal;
        printf("finalValue is: %f\n", finalVal);

    }

    //if length is 64 then converting a 32-bit IEE 754 Number to decimal



    //printf("%s\n", line);
    printf("the length is %d\n", length);
    return 0;
}

char* intToString(int num) {
    int number = 0;
    int numChar = 0;
    while(num > pow(10, numChar)) {
        numChar+=1;
    }
    printf("%d", numChar);
    char* res = (char*)malloc(sizeof(char)*numChar);
}