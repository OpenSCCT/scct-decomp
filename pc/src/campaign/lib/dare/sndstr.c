/* sndstr.c -- functions at file offsets 0x7491c0 to 0x7492a0. */

#include "snderr.h"
#include "sndstr.h"

/* Inputs are single-byte strings. Only uppercase ASCII letters change case. */
static __forceinline char sound_lower(char c)
{
    if (c >= 'A' && c <= 'Z')
        c += 'a' - 'A';
    return c;
}

long __stdcall SND_fn_lStriCmp(const char *left, const char *right)
{
    char a, b;
    do {
        a = *left;
        b = *right;
        a = sound_lower(a);
        b = sound_lower(b);
        if (a != b || b == 0)
            return a - b;
        ++left;
        ++right;
    } while (1);
}

char *__stdcall SND_fn_lStrLwr(char *text)
{
    char *p;
    for (p = text; *p != 0; ++p) {
        if (*p >= 'A' && *p <= 'Z')
            *p += 'a' - 'A';
    }
    return text;
}

/* Bounded string copy and concatenation (sndstr.c) */

/* SND_fn_vStrncpy: size counts the terminator; a longer source is cut and reported */
void __stdcall SND_fn_vStrncpy(char *dest, const char *src, unsigned int size)
{
    int truncated = 0;
    if (size > 0) {
        if (strlen(src) + 1 > size) {
            truncated = 1;
            SND_fn_vDisplayErrorEx(E_uwSndGenericWarning,
                                   "Could not copy entirely source into destination string.", 3);
        }
        strncpy(dest, src, size);
        if (truncated)
            dest[size - 1] = 0;
    }
}

/* SND_fn_vStrncat: size counts the terminator; a longer result is cut and reported */
void __stdcall SND_fn_vStrncat(char *dest, const char *src, unsigned int size)
{
    if (size > 0 && size > strlen(dest) + 1) {
        if (strlen(dest) + strlen(src) + 1 > size)
            SND_fn_vDisplayErrorEx(E_uwSndGenericWarning,
                                   "Could not copy entirely source into destination string.", 3);
        strncat(dest, src, size - strlen(dest) - 1);
    }
}
