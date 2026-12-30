#include "m2c_prelude.h"

extern u8 *D_00427A04;
extern u8 *g_render_data_base;
extern s8 D_00427860[];
extern void *memset(void *, s32, u32);
extern void func_00229400(s8 *, s32);
extern u8 *func_0021EA30(s32);
static inline s32 all_empty(void)
{
    s32 i;
    for (i = 0; i < *(s32 *)(g_render_data_base + 0x8918); i++) {
        if (*(s16 *)(func_0021EA30(i) + 0x1A) != -1)
            return 0;
    }
    return 1;
}
void func_00229640(s8 *result)
{
    u8 *state = D_00427A04;
    s32 empty;
    s32 count;
    s32 i;

    memset(result, 0, 0x10);
    empty = 1;
    result[6] = 1;
    if (*(s32 *)(state + 0x10B0) & 2)
        return;
    if (*(s16 *)(state + 0x10C0) != -1) {
        func_00229400(result, *(s16 *)(state + 0x10C0));
    } else {
        result[6] = 1;
        for (i = 0; i < *(s32 *)(g_render_data_base + 0x8918); i++) {
            if (*(s16 *)(func_0021EA30(i) + 0x1A) != -1) {
                empty = 0;
                break;
            }
        }
        if (empty)
            count = *D_00427860 ? 8 : 2;
        else
            count = *(s32 *)(g_render_data_base + 0x8918);
        for (i = 0; i < count; i++) {
            if (empty) {
                func_00229400(result, i);
            } else {
                s32 value = *(s16 *)(func_0021EA30(i) + 0x1A);
                if (value != -1)
                    func_00229400(result, value);
            }
        }
    }
    if (result[0] > 0)
        result[0] = 1;
    if (result[0] < 0)
        result[0] = -1;
    if (result[1] > 0)
        result[1] = 1;
    if (result[1] < 0)
        result[1] = -1;
}
