#include "m2c_prelude.h"
extern u8 *D_00427A54;
extern u8 *g_render_data_base;
typedef struct { char pad[0x2c]; volatile int flags; } Entry;
void func_002461D0(int arg0, int arg1)
{
    s8 *p = (s8 *)(g_render_data_base + arg0 * 0x2030 + 0x830);
    Entry *e = (Entry *)(D_00427A54 + arg0 * 128);
    switch (arg1) {
    case 0:
    case 1:
        if (p[0xCBD]) {
            e->flags |= 1;
            e->flags &= ~8;
        } else {
            e->flags &= ~1;
            e->flags &= ~8;
        }
        break;
    case 2:
        e->flags &= ~1;
        e->flags |= 8;
        break;
    case 3:
        e->flags |= 1;
        e->flags |= 8;
        break;
    }
}
