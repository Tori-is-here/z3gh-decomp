/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* fn_12_24760: from https://github.com/karamzov123/fzero-gx-decomp (src/rel/movie_module/fn_12_24760.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern void *func_001A1CE0(void);
extern int func_001A1EF8(void *movie, u32 *result);
extern void func_001A1DA8(void *movie);
u32 func_00191190(void)
{
    void *movie;
    u32 result;
    movie = func_001A1CE0();
    if (movie == 0) {
        return 0;
    }
    if (func_001A1EF8(movie, &result) == 0) {
        result = 0;
    }
    func_001A1DA8(movie);
    return result;
}
