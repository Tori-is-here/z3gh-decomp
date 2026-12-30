#include "m2c_prelude.h"

s32 func_0021E7B0(s32);
void func_0025B480(u8 *);
void collect_and_render_records_for_node(s32);
void set_resource_translation_context(s32, s32);
s32 update_render_state_token_pair(s32, s32);
extern u8 *D_00427A04;
extern s32 D_00427EB8;
extern u8 *D_00428160;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_0025B8D0(u8 *arg0)
{
    s32 *base;
    u8 *obj;
    u8 *new_var2[2];
    s32 tok;
    s32 i;
    s32 v;
    s32 *bp;
    u8 *op;
    base = (s32 *)(arg0 + 0x30);
    obj = *((u8 **)(arg0 + 0x30));
    new_var2[0] = D_00427A04;
    if (func_0021E7B0(0x80000000) == 0 || *((s8 *)(D_00428160 + 0x89b5)) != 0) {
        return;
    }
    v = *((s32 *)(new_var2[0] + 0x10EC));
    D_004282F8 = v;
    D_00428300 = 0x04000000;
    D_004282FC = 0;
    set_resource_translation_context(v, 0x04000000);
    D_00427EB8 = 0;
    collect_and_render_records_for_node(base[1]);
    collect_and_render_records_for_node(base[2]);
    i = 0;
    bp = base;
    op = obj;
    for (; i < 2; i++) {
        collect_and_render_records_for_node(bp[3]);
        v = bp[5];
        if (v != 0) {
            collect_and_render_records_for_node(v);
        }
        tok = update_render_state_token_pair(2, 0x335AB);
        if (*((s16 *)(op + 0x30)) != 0) {
            collect_and_render_records_for_node(bp[7]);
        }
        update_render_state_token_pair(2, tok);
        bp++;
        op += 2;
    }

    func_0025B480(obj);
    for (i = 0; i < 2; i++) {
        v = base[11];
        if (((void *)v) != 0) {
            collect_and_render_records_for_node(v);
        }
        base++;
    }
}
