/* versus_speex_misc.c -- the messages and random signals of the Speex 1.1.6 codec */
#include <stdio.h>
#include <stdlib.h>
#include "versus_speex.h"

/* print_vec: prints a named list of numbers. */
void print_vec(float *vec, int len, char *name)
{
    int i;

    printf("%s ", name);
    for (i = 0; i < len; i++) {
        printf(" %f", vec[i]);
    }
    printf("\n");
}

/* speex_error: reports an error and ends the program. */
void speex_error(const char *str)
{
    fprintf(stderr, "Fatal error: %s\n", str);
    exit(1);
}

/* speex_warning: reports a problem. */
void speex_warning(const char *str)
{
    fprintf(stderr, "warning: %s\n", str);
}

/* speex_warning_int: reports a problem and the number behind it. */
void speex_warning_int(const char *str, int val)
{
    fprintf(stderr, "warning: %s %d\n", str, val);
}

/* speex_rand_vec: adds noise of the given strength to a signal. */
void speex_rand_vec(float std, spx_sig_t *data, int len)
{
    int i;

    for (i = 0; i < len; i++) {
        data[i] += 3.0 * std * ((((float)rand()) / RAND_MAX) - .5);
    }
}

/* speex_rand: one sample of noise of the given strength. */
float speex_rand(float std)
{
    return 3 * std * ((((float)rand()) / RAND_MAX) - .5);
}
