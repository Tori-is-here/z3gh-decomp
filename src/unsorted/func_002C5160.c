#include "m2c_prelude.h"

void func_002A47A0(void *, s32, f32, f32, s32);
void func_002A4CE0(u8 *);
s32 func_002B0170(s32);
void func_002C1970(void);
void func_002C2290(u8 *);
void func_002C3400(u8 *);
typedef struct tcb_record tcb_record;
void func_002C4C60(tcb_record *);
void func_002C7BD0(void *);
void func_002C7E30(s32);
void begin_fade_decrement(s32,s32);
s32 dispatch_registered_resource_format(u8 *);
typedef struct FileRequest FileRequest;
void release_file_request(FileRequest *,s32);
s32 request_audio_resource_on_route(s32,u32,s32);
void set_audio_route_gain(s32, f32);
extern s32 D_00427980;
extern u8 *g_mode_reset_word_004284DC;
extern f32 D_004960CC[];

void func_002C5160(u8 *arg0)
{
    struct {
        u8 data[16];
        u32 mode;
        u32 flags;
        u8 rest[24];
    } sp40;
    s32 var_s1;
    s32 var_s0;
    u8 *temp_v0;
    u8 *temp_v1;
    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_v1 = g_mode_reset_word_004284DC + var_s0;
        temp_v0 = *((u8 **)temp_v1);
        if (temp_v0 != 0) {
            *((s32 *)(temp_v1 + 0x1C)) = *((s32 *)(temp_v0 + 0x40));
            *((s32 *)(*((u8 **)(g_mode_reset_word_004284DC + var_s0)) + 0x40)) = 0;
            release_file_request(*((FileRequest **)(g_mode_reset_word_004284DC + var_s0)), 0);
            *((u8 **)(g_mode_reset_word_004284DC + var_s0)) = 0;
            dispatch_registered_resource_format(*((u8 **)(*((u8 **)(g_mode_reset_word_004284DC + var_s0 + 0x1C)) + 0x50)));
        }
        var_s1 += 1;
        var_s0 += 4;
    } while (var_s1 < 7);
    *((s32 *)(g_mode_reset_word_004284DC + 0x14C)) = *((s32 *)(*((u8 **)(g_mode_reset_word_004284DC + 0x1C)) + 0x50));
    *((s32 *)(g_mode_reset_word_004284DC + 0x158)) = *((s32 *)(*((u8 **)(g_mode_reset_word_004284DC + 0x20)) + 0x50));
    if (*((s32 *)(g_mode_reset_word_004284DC + 0x280)) != 0) {
        *((s32 *)(g_mode_reset_word_004284DC + 0x150)) = *((s32 *)(*((u8 **)(g_mode_reset_word_004284DC + 0x24)) + 0x50));
        *((s32 *)(g_mode_reset_word_004284DC + 0x15C)) = *((s32 *)(*((u8 **)(g_mode_reset_word_004284DC + 0x28)) + 0x50));
        *((s32 *)(g_mode_reset_word_004284DC + 0x154)) = *((s32 *)(*((u8 **)(g_mode_reset_word_004284DC + 0x2C)) + 0x50));
        *((s32 *)(g_mode_reset_word_004284DC + 0x160)) = *((s32 *)(*((u8 **)(g_mode_reset_word_004284DC + 0x30)) + 0x50));
    }
    func_002A4CE0(*((u8 **)(g_mode_reset_word_004284DC + 0x25C)));
    func_002C7E30(*(*((s32 **)(g_mode_reset_word_004284DC + 0x25C))));
    sp40.mode = 2;
    sp40.flags = 0;
    func_002C7BD0(&sp40);
    D_00427980 = 0x3E19999A;
    func_002A47A0(*((s32 **)(g_mode_reset_word_004284DC + 0x25C)), func_002B0170(*((s32 *)(g_mode_reset_word_004284DC + 0x28C))), 1.0f, 0.0f,
                 1);
    func_002C1970();
    begin_fade_decrement(-1, 0);
    if (*((s32 *)(g_mode_reset_word_004284DC + 0x284)) != 0) {
        set_audio_route_gain(0, D_004960CC[0]);
        request_audio_resource_on_route(0, 0x210B2, 0);
    }
    *((s32 *)(g_mode_reset_word_004284DC + 0x27C)) = 2;
    if (*((s32 *)(g_mode_reset_word_004284DC + 0x280)) != 0) {
        *((s32 *)(g_mode_reset_word_004284DC + 0x410)) = 0;
        *((s32 *)(g_mode_reset_word_004284DC + 0x414)) = 0x3C;
        *((void **)(arg0 + 0x1C)) = (func_002C2290 == 0) ? (0) : (func_002C2290);
    } else {
        if (*((s32 *)(g_mode_reset_word_004284DC + 0x2D8)) == 0) {
            *((void **)(arg0 + 0x1C)) = (func_002C3400 == 0) ? (0) : (func_002C3400);
            func_002C3400(arg0);
        } else {
            *((void **)(arg0 + 0x1C)) = (func_002C4C60 == 0) ? (0) : (func_002C4C60);
        }
    }
}
