#include "m2c_prelude.h"

typedef struct Root Root;
extern void func_0020B650(Root *);
extern void func_00247780(s32);
extern void func_002C7380(void);
extern void *D_00427A54;
extern u8 D_00409190[], D_00409310[];
extern f32 D_00409990[][4];

typedef struct {
    s8 pad_0[0x8C];
    f32 unk_8C;
    s8 pad_90[0xC];
    f32 unk_9C;
    s8 pad_A0[0xC];
    f32 unk_AC;
    s8 pad_B0[0xC];
    f32 unk_BC;
} S_object_a;

void func_00244A70(s32 index)
{
    u8 *const state = ((u8 *)D_00427A54) + index * 128;
    const u8 *const entries_a = D_00409190 + index * 192;
    const u8 *const entries_b = D_00409310 + index * 192;
    s32 selector_a = *((s8 *)(state + 0x3B));
    S_object_a *object_a;
    u8 *object_b;
    const f32 *params_a;
    const f32 *params_b;
    s16 mode;
    if (selector_a == -1) {
        return;
    }
    object_a = (S_object_a *)(*((u8 *const *)(entries_a + 0x24)));
    object_b = *((u8 *const *)(entries_b + 0x24));
    params_a = D_00409990[selector_a];
    params_b = D_00409990[*((s8 *)(state + 0x3C))];
    object_a->unk_8C = params_a[0];
    object_a->unk_9C = params_a[1];
    object_a->unk_AC = params_a[2];
    object_a->unk_BC = params_a[3];
    *((f32 *)(object_b + 0x8C)) = params_b[0];
    *((f32 *)(object_b + 0x9C)) = params_b[1];
    *((f32 *)(object_b + 0xAC)) = params_b[2];
    *((f32 *)(object_b + 0xBC)) = params_b[3];
    mode = *((s16 *)(((u8 *)D_00427A54) + 0x100));
    switch (mode) {
    case 0:
        func_00247780(index);
        break;

    case 1:
        func_002C7380();
        break;
    }

    object_a->unk_8C *= *((f32 *)(state + 0x28));
    object_a->unk_9C *= *((f32 *)(state + 0x28));
    object_a->unk_AC *= *((f32 *)(state + 0x28));
    object_a->unk_BC *= *((f32 *)(state + 0x28));
    *((f32 *)(object_b + 0x8C)) *= *((f32 *)(state + 0x28));
    *((f32 *)(object_b + 0x9C)) *= *((f32 *)(state + 0x28));
    *((f32 *)(object_b + 0xAC)) *= *((f32 *)(state + 0x28));
    *((f32 *)(object_b + 0xBC)) *= *((f32 *)(state + 0x28));
    func_0020B650(*((Root **)(state + 0x40)));
    func_0020B650(*((Root **)(state + 0x44)));
}
