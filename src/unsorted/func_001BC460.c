#include "m2c_prelude.h"
#include "vu_inline.h"
void scale_vector4(f32, f32 *, const f32 *);
void update_character_contact_query_state(void *, s32);
void apply_character_animation_constraint_transform(void *, u32);
void record_character_animation_status_event(int, u8 *);
extern void (*D_0041FB14[])(u8 *);
extern void (*D_0041FB18[])(u8 *);
extern u8 *D_00428160;

void func_001BC460(u8 *arg0)
{
    const f32 *rate_ptr;
    f32 sp30[4];
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f3;
    f32 base;
    u8 *temp_s0;
    u8 *temp_v1;
    rate_ptr = (const f32 *)(arg0 + 0xC9C);
    temp_f12 = *((f32 *)(D_00428160 + 0x8930)) * *rate_ptr;
    temp_f1 = *((f32 *)(arg0 + 0xD4)) + -0.08f * temp_f12;
    *((f32 *)(arg0 + 0xD4)) = temp_f1;
    if (temp_f1 < -2.5f) {
        *((f32 *)(arg0 + 0xD4)) = -2.5f;
    }
    scale_vector4(temp_f12, sp30, (const f32 *)(arg0 + 0xD0));
    temp_v1 = arg0 + 0x40;
    vu_add(temp_v1, temp_v1, sp30);
    update_character_contact_query_state(arg0, 0);
    apply_character_animation_constraint_transform(arg0, 1);
    temp_s0 = *((u8 **)(arg0 + 0xBB4));
    temp_f3 = *((f32 *)(arg0 + 0x1848));
    if (*((f32 *)(arg0 + 0x654)) <= temp_f3 + 0.5f * *((f32 *)(temp_s0 + 0xC))) {
        *((f32 *)(arg0 + 0x44)) = temp_f3;
        *((s16 *)(arg0 + 0xCB4)) = *((s16 *)(arg0 + 0x1822)) & 1;
        *((s16 *)(arg0 + 0x1820)) = 0;
        *(arg0 + 0x2004) = 1;
        *(arg0 + 0x1FFB) = 1;
        *((s16 *)(arg0 + 0xCB6)) = 0;
        *(arg0 + 0x2006) = 0;
        D_0041FB14[0](arg0);
        record_character_animation_status_event(1, arg0);
    }
    if (*((s8 *)(arg0 + 0x1FF9)) != 0 && *((s8 *)(arg0 + 0x1FF8)) != -1) {
        base = *((f32 *)(arg0 + 0x1848));
        if (!(*((f32 *)(arg0 + 0x64)) < base + 2.0f * *((f32 *)(temp_s0 + 0xC))) &&
            *((f32 *)(arg0 + 0x64)) <= *((f32 *)(arg0 + 0x181c)) && *((f32 *)(arg0 + 0xD4)) < 0.0f) {
            *((s16 *)(arg0 + 0xCB4)) = *((s16 *)(arg0 + 0x1822)) & 1;
            *((s16 *)(arg0 + 0x1820)) = 0;
            *(arg0 + 0x2004) = 1;
            *(arg0 + 0x1FFB) = 1;
            *((s16 *)(arg0 + 0xCB6)) = 0;
            *(arg0 + 0x2006) = 0;
            D_0041FB18[0](arg0);
            record_character_animation_status_event(1, arg0);
        }
    }
}
