#include "m2c_prelude.h"
#include "vu_inline.h"

void advance_character_frame_state_with_unit_scale(u8 *, int);
void record_character_animation_status_event(int, u8 *);
void scale_vector4(void *, void *, float);
void update_character_contact_query_state(u8 *, int);
extern struct { void (*callback)(u8 *); char padding[32]; } D_0041FB30;
extern u8 *D_00428160;

void func_001B9E50(u8 *arg0)
{
    float sp30[4];
    float temp_f20 = *((float *)(D_00428160 + 0x8930)) * *((float *)(arg0 + 0xC9C));
    float elapsed;
    s32 limit;
    advance_character_frame_state_with_unit_scale(arg0, 0);
    elapsed = *((float *)(arg0 + 0x1830)) - *((float *)(arg0 + 0x1834));
    limit = *((s32 *)(arg0 + 0xC5C));
    if (*((s32 *)(arg0 + 0xC64)) && elapsed < limit) {
        *(arg0 + 0x2004) = 1;
        *(arg0 + 0x1FFB) = 1;
        *((s16 *)(arg0 + 0xCB6)) = 0;
        *(arg0 + 0x2006) = 0;
        D_0041FB30.callback(arg0);
        record_character_animation_status_event(1, arg0);
    } else {
        u8 *dst;
        scale_vector4(sp30, arg0 + 0xD0, temp_f20);
        dst = arg0 + 0x40;
        vu_add(dst, dst, sp30);
        update_character_contact_query_state(arg0, 0);
        *((float *)(arg0 + 0x44)) = *((float *)(arg0 + 0x1848));
        *((float *)(arg0 + 0x1834)) += temp_f20;
    }
}
