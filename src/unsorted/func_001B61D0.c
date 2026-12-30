#include "m2c_prelude.h"
void func_001AD910(void *);
void func_001EA470(s32,s32,s32,s32,float,float);
void func_0021A570(s32,void *);
void advance_character_frame_state_with_unit_scale(void *,s32);
s32 query_character_animation_timed_random_gate(void *);
void record_character_animation_status_event(s32,void *);
s32 select_character_render_action_callback(void *);
s32 select_character_render_callback_from_animation_state(void *);
void set_character_animation_transform(void *);
extern void (*const D_0041FAD0[])();
extern void (*const D_0041FB0C[])();
extern u8 *D_00428160;
typedef struct { s32 x[3]; s32 flag; s32 value; s32 pad[7]; } Event;
static inline s32 test_flag(s32 mask) {
 if(D_00428160) { return *(s32 *)(D_00428160+0x8AE8)&mask; } else { return 0; }
}
static inline s32 gate(u8 *arg0, float time, u8 *state) {
 if(test_flag(0x20)) return 1;
 if(test_flag(0x10)) return 0;
 if(!(*(s8 *)(arg0+(0x2013)))) {
  if(*(s16 *)(state+0x44) > -1) {
   return (float)(*(s32 *)(arg0+(0x13B0)))<time;
  }
  return query_character_animation_timed_random_gate(arg0);
 }
 return 1;
}
static inline void set_flags(u8 *arg0) {
 (*(u16 *)(arg0+(0xCB2)))=1;
 if((*(s8 *)(arg0+(0x2010)))) (*(u16 *)(arg0+(0xCB2))) = (*(u16 *)(arg0+(0xCB2))) | 0x8000;
 if((*(s8 *)(arg0+(0x2011)))) (*(u16 *)(arg0+(0xCB2)))|=0x4000;
}
void func_001B61D0(u8 *arg0)
{
    Event sp60;
    Event sp30;
    s32 w;
    s32 result;
    u8 *temp_s0;
    float time;
    advance_character_frame_state_with_unit_scale(arg0, 0);
    if (*((s16 *)(arg0 + 0xCB4)) == 0 && *((s8 *)(arg0 + 0xCBD)) == 1 &&
        !(*((float *)(arg0 + 0xCB8)) <= 5.0f)) {
        *(arg0 + 0xCBD) = 0;
        *(arg0 + 0x2004) = 1;
        *(arg0 + 0x2003) = 1;
        *(arg0 + 0x1FFD) = 0;
        sp60.value = *((s32 *)(arg0 + 0x1350));
        sp60.flag = 1;
        func_0021A570(14, &sp60);
        func_001EA470(1, 0x53, 0, 0, 0.0f, 1.0f);
    } else {
        if (!(*((float *)(arg0 + 0xCB8)) <= 10.0f)) {
            set_flags(arg0);
        }
    }
    if (*((s16 *)(arg0 + 0xCB4)) == 0) {
        time = *((float *)(arg0 + 0xCB8));
        if (time < 10.0f) {
            temp_s0 = arg0 + 0x1360;
            w = gate(arg0, time, temp_s0);
            if (w) {
                if (!(*((s8 *)(arg0 + 0x1FF9)))) {
                    *(arg0 + 0x1FF9) = 1;
                    *((s32 *)(arg0 + 0x1868)) = 4;
                    set_character_animation_transform(arg0);
                }
                result =
                    (*((float *)(temp_s0 + 0x30)) - *((float *)(temp_s0 + 0x38)) > 0.0f) ? (0xFE) : (0xFC);
                *((s32 *)(arg0 + 0xB70)) = result;
                *(arg0 + 0xCBD) = 0;
                *(arg0 + 0x2004) = 1;
                sp30.value = *((s32 *)(arg0 + 0x1350));
                sp30.flag = 1;
                func_0021A570(14, &sp30);
                func_001EA470(1, 0x53, 0, 0, 0.0f, 1.0f);
                func_001AD910(temp_s0);
                *((s16 *)(arg0 + 0xCB4)) = 1;
                *(arg0 + 0x2004) = 1;
                *(arg0 + 0x1FFB) = 1;
                *(arg0 + 0x2006) = 0;
                D_0041FB0C[0](arg0);
                record_character_animation_status_event(1, arg0);
                *(arg0 + 0x201B) = 1;
                return;
            }
        }
    }
    if (*((s32 *)(arg0 + 0xC64))) {
        *((s32 *)(arg0 + 0x1868)) = 1;
        if (*((s8 *)(arg0 + 0x1FF9)) && *((float *)(arg0 + 0x44)) -
                                                *((float *)(*((u8 **)(arg0 + 0xBB4)) + 0xC)) -
                                                *((float *)(arg0 + 0x1848)) <=
                                            0.0f) {
            *(arg0 + 0x1FF9) = 0;
            *((s32 *)(arg0 + 0x1868)) |= 8;
            *((float *)(arg0 + 0xCA4)) = 0.1f;
            *((float *)(arg0 + 0xCA8)) = 0.1f;
        }
        if (*((s16 *)(arg0 + 0x13A4)) > -1) {
            result = select_character_render_action_callback(arg0);
        } else {
            result = select_character_render_callback_from_animation_state(arg0);
        }
        set_character_animation_transform(arg0);
        if (result == 0) {
            *((s16 *)(arg0 + 0xCB4)) = 1;
        } else {
            *((s16 *)(arg0 + 0xCB4)) = 0;
        }
        *(arg0 + 0x2004) = 1;
        *(arg0 + 0x1FFB) = 1;
        if (result != 15) {
            *((s16 *)(arg0 + 0xCB6)) = 0;
        }
        *(arg0 + 0x2006) = 0;
        D_0041FAD0[result](arg0);
        record_character_animation_status_event(1, arg0);
    }
}
