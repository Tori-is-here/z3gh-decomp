#include "common.h"

void func_0016C258(void *);
void func_0016BE60(void *);

void func_0016BF90(s8 *arg0)
{
    if (arg0 != NULL) {
        func_0016C258(arg0);
        if (*arg0 != 1) {
            goto block_3;
        }
        *arg0 = 0;
        func_0016BE60(arg0);
    }
block_3:
    return;
}
