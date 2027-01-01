/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc/kfiv_strcasecmp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libc/string/strcasecmp.c, MIT); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

extern const char D_004160A8[];
int strcasecmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && ({
                              int __x = (*s1);
                              ((D_004160A8 + 1)[(int)(__x)] & 01) ? (__x - 'A' + 'a') : __x;
                          }) == ({
                              int __x = (*s2);
                              ((D_004160A8 + 1)[(int)(__x)] & 01) ? (__x - 'A' + 'a') : __x;
                          })) {
        s1++;
        s2++;
    }

    return ({
               int __x = (*(unsigned char *)s1);
               ((D_004160A8 + 1)[(int)(__x)] & 01) ? (__x - 'A' + 'a') : __x;
           }) -
           ({
               int __x = (*(unsigned char *)s2);
               ((D_004160A8 + 1)[(int)(__x)] & 01) ? (__x - 'A' + 'a') : __x;
           });
}
