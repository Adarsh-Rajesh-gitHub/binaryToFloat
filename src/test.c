#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "tF.h"
#include <stdint.h>

static void run_and_read(const char *cmd, char *got, size_t got_sz) {
    got[0] = '\0';
    system(cmd);

    FILE *f = fopen("out.txt", "r");
    if (!f) { snprintf(got, got_sz, "<no out.txt>"); return; }

    size_t used = 0;
    while (fgets(got + used, (int)(got_sz - used), f)) {
        used = strlen(got);
        if (used + 1 >= got_sz) break;
    }
    fclose(f);

    // trim trailing newlines
    while (used > 0 && (got[used-1] == '\n' || got[used-1] == '\r')) {
        got[--used] = '\0';
    }
}
int main() {
    int fails = 0;

    char *prog = "./Conv";

    char *in[] = {
        "00111111100000000000000000000000",
        "10111111100000000000000000000000",
        "01000000000000000000000000000000",
        "00111111000000000000000000000000",
        "01000001010101000000000000000000",
        "11000001010101000000000000000000",
        "00000000000000000000000000000000",
        "10000000000000000000000000000000",
        "01111111100000000000000000000000",
        "11111111100000000000000000000000",
        "01111111110000000000000000000000",
        "00000000000000000000000000000001",
        "0011111111110000000000000000000000000000000000000000000000000000", // 1.0 //cop pasted all cases form spec and the specil ones
        "1011111111110000000000000000000000000000000000000000000000000000", // -1.0
        "0100000000000000000000000000000000000000000000000000000000000000", // 2.0
        "0011111111100000000000000000000000000000000000000000000000000000", // 0.5
        "0100000000101010100000000000000000000000000000000000000000000000", // 13.25
        "1100000000101010100000000000000000000000000000000000000000000000", // -13.25
        "0000000000000000000000000000000000000000000000000000000000000000", // +0
        "1000000000000000000000000000000000000000000000000000000000000000", // -0
        "0111111111110000000000000000000000000000000000000000000000000000", // +inf
        "1111111111110000000000000000000000000000000000000000000000000000", // -inf
        "0111111111111000000000000000000000000000000000000000000000000000", // NaN (quiet NaN)
        "0000000000000000000000000000000000000000000000000000000000000001", // smallest +denormal
        "0100001000100000000000000000000000000000000000000000000000000000", //3.4359738368e10
        "0011110101110100000000000000000000000000000000000100101001000101" //1.13686837722e-12
    };

    char *exp[] = {
        "1.0",
        "-1.0",
        "2.0",
        "0.5",
        "13.25",
        "-13.25",
        "+0",
        "-0",
        "inf",
        "-inf",
        "NaN",
        "1.40130e-45",
        
        "1.0",
        "-1.0",
        "2.0",
        "0.5",
        "13.25",
        "-13.25",
        "+0",
        "-0",
        "inf",
        "-inf",
        "NaN",
        "4.94065645841e-324",
        "3.4359738368e10",
        "1.13686837722e-12"
    };

    int ntests = sizeof(in) / sizeof(in[0]);

    for (int i = 0; i < ntests; i++) {

        char cmd[512];
        sprintf(cmd, "%s %s > out.txt", prog, in[i]);
        system(cmd);

        FILE *f = fopen("out.txt", "r");
        if (!f) { printf("could not open out.txt\n"); return 1; }

        char got[512];
        got[0] = '\0';
        fgets(got, sizeof(got), f);
        fclose(f);

        int L = strlen(got);
        if (L > 0 && got[L-1] == '\n') got[L-1] = '\0';

        if (strcmp(got, exp[i]) == 0) {
            //printf("PASS %d\n", i+1);
            printf("Pass %d  in=%s  got=%s  exp=%s\n", i+1, in[i], got, exp[i]);
        } else {
            printf("----------FAIL %d  in=%s  got=%s  exp=%s\n", i+1, in[i], got, exp[i]);
            fails++;
        }
    }

    // -------------------- ADDED: decimal -> IEEE (single + double) --------------------

    // These match the autograder’s dec_to_ieee expected outputs you pasted.
    char *dec_single_in[] = {
        "13.25",
        "-13.25",
        "1.0",
        "0.133",
        "1.8446744073709552e19",
        "-0.62890625"
    };

    char *dec_single_exp[] = {
        "01000001010101000000000000000000",
        "11000001010101000000000000000000",
        "00111111100000000000000000000000",
        "00111110000010000011000100100111",
        "01011111100000000000000000000000",
        "10111111001000010000000000000000"
    };

    char *dec_double_in[] = {
        "13.25",
        "-13.25",
        "1.0",
        "0.133",
        "1.8446744073709552e19",
        "-0.62890625"
    };

    char *dec_double_exp[] = {
        "0100000000101010100000000000000000000000000000000000000000000000",
        "1100000000101010100000000000000000000000000000000000000000000000",
        "0011111111110000000000000000000000000000000000000000000000000000",
        "0011111111000001000001100010010011011101001011110001101010100000",
        "0100001111110000000000000000000000000000000000000000000000000000",
        "1011111111100100001000000000000000000000000000000000000000000000"
    };

    const char *fmts_single[] = { "%s -s %s > out.txt" };
    const char *fmts_double[] = { "%s -d %s > out.txt" };

    int ndec_single = (int)(sizeof(dec_single_in) / sizeof(dec_single_in[0]));
    for (int i = 0; i < ndec_single; i++) {
        int ok = 0;
        char last_got[512] = "";

        for (int t = 0; t < (int)(sizeof(fmts_single) / sizeof(fmts_single[0])); t++) {
            char cmd[512];
            sprintf(cmd, fmts_single[t], prog, dec_single_in[i]);

            char got[512];
            run_and_read(cmd, got, sizeof(got));
            strcpy(last_got, got);

            if (strcmp(got, dec_single_exp[i]) == 0) { ok = 1; break; }
        }

        if (ok) {
            printf("Pass DEC->IEEE single %d  in=%s  got=%s  exp=%s\n",
                   i+1, dec_single_in[i], dec_single_exp[i], dec_single_exp[i]);
        } else {
            printf("----------FAIL DEC->IEEE single %d  in=%s  got=%s  exp=%s\n",
                   i+1, dec_single_in[i], last_got, dec_single_exp[i]);
            fails++;
        }
    }

    int ndec_double = (int)(sizeof(dec_double_in) / sizeof(dec_double_in[0]));
    for (int i = 0; i < ndec_double; i++) {
        int ok = 0;
        char last_got[512] = "";

        for (int t = 0; t < (int)(sizeof(fmts_double) / sizeof(fmts_double[0])); t++) {
            char cmd[512];
            sprintf(cmd, fmts_double[t], prog, dec_double_in[i]);

            char got[512];
            run_and_read(cmd, got, sizeof(got));
            strcpy(last_got, got);

            if (strcmp(got, dec_double_exp[i]) == 0) { ok = 1; break; }
        }

        if (ok) {
            printf("Pass DEC->IEEE double %d  in=%s  got=%s  exp=%s\n",
                   i+1, dec_double_in[i], dec_double_exp[i], dec_double_exp[i]);
        } else {
            printf("----------FAIL DEC->IEEE double %d  in=%s  got=%s  exp=%s\n",
                   i+1, dec_double_in[i], last_got, dec_double_exp[i]);
            fails++;
        }
    }

    printf("fails=%d\n", fails);
    return fails;
}