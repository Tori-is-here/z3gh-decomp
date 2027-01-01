/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern int func_00191F78(void *module);
typedef struct MovieTable2 {
    u8 pad_0000[0x34];
    int tbl[(0x144 - 0x34) / 4];
    void *arg3;
    void *arg4;
} MovieTable2;
typedef struct MovieModule2 {
    u8 pad_0000[0x1c2c];
    MovieTable2 *movie_table;
} MovieModule2;
extern int func_00191D58(int arg0, int arg1);
int func_00192138(MovieModule2 *module, int index, int value, int arg3, int arg4)
{
    MovieTable2 *table;
    if (func_00191F78(module) != 0) {
        return func_00191D58(0, (int)0xff000171);
    }
    if ((u32)(index - 0xbc) < 0x44) {
        table = module->movie_table;
        table->tbl[index - 0xbc] = value;
        table->arg4 = (void *)arg4;
        table->arg3 = (void *)arg3;
    }
    return 0;
}
