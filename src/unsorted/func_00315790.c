#include "m2c_prelude.h"
#include "chooser_tcb.h"

s32 allocate_pool_block(s32, s32, void *, s32);
void memset_00125858();
tcb_record *register_tcb(ChooserFrame, ChooserFrame, u32, u32, u32, const char *);
void set_global_flag_001F35C0(void);
extern char D_004275C0[];
extern char D_004275E0[];
extern u8 *D_0042856C;
extern void func_00315180(tcb_record *);

void func_00315790(void)
{
    void *p;
    u8 *s;
    s32 v;
    p = D_0042856C;
    {
        tcb_record *t = register_tcb(&func_00315180, 0, 0x2000, 8, 2, D_004275C0);
        *((void **)(((u8 *)p) + 0x8)) = t;
        s = (u8 *)(&t->rest[1]);
        ((s32 *)s)[1] = 0xA;
    }
    v = allocate_pool_block(0x20, 0, D_004275E0, 0x9c);
    *((s32 *)s) = v;
    s = (u8 *)v;
    memset_00125858(s, 0, 0x20);
    *(s + 0x10) = 1;
    set_global_flag_001F35C0();
}
