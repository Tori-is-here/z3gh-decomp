#include "m2c_prelude.h"

void func_00134600(s32, s32);
void func_002FB130(u8 *);
s32 func_002FF8B0(s32);
void append_render_queue_record(s32);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *g_mode_reset_word_004284DC;
extern u8 *D_0042854C;
extern u16 D_0058664E[];
extern s8 D_0046A5D6[];
extern void func_002FB8B0();

void func_002FBAC0(u8 *arg0)
{
    u8 *s3;
    u8 *g;
    s32 i;
    u8 *p1;
    u8 *p0;
    s32 a;
    s3 = *((u8 **)(arg0 + 0x30));
    g = D_0042854C;
    flush_render_queue_records();
    func_00134600(0, 0);
    a = *((s32 *)(g + 0x10));
    D_004282F8 = a;
    D_00428300 = 0x5000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x5000);
    D_00427EB8 = 0;
    func_002FB130(s3);
    i = 0;
    if (s3[0x174] < 5) {
        p1 = s3;
        p0 = s3;
        do {
            if (*((u16 *)(p1 + 0x12c)) != 0xFFFF) {
                append_render_queue_record(*((s32 *)(p0 + 4)));
            }
            p1 += 2;
            p0 += 4;
            i++;
        } while (i < 0x24);
    }
    flush_render_queue_records();
    func_00134600(0, 0);
    if (*((s32 *)(g_mode_reset_word_004284DC + 0x27c)) == 2 && ((void *)(D_0058664E[*D_0046A5D6 * 0x5C] & 0x4000)) != 0) {
        goto L;
    }
    return;
L:
    *((s32 *)(s3 + 0x114)) = func_002FF8B0(4);

    {
        s32 v;
        v = (func_002FB8B0 == 0) ? (0) : ((s32)func_002FB8B0);
        *((s32 *)(arg0 + 0x1C)) = v;
    }
}
