#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Descriptor Descriptor;
typedef struct SceneEffectRender_30 SceneEffectRender_30;
typedef struct Obj_00266390_a0 {
    s8 * unk_0;
    s32 unk_4;
    u8 pad_8[0x4];
    s32 unk_C;
    s32 unk_10;
    u8 pad_14[0x30];
    s32 unk_44[6];
    u8 pad_5C[0x1c];
    s32 unk_78[5];
    Descriptor * unk_8C;
    SceneEffectRender_30 * unk_90;
    u16 unk_94;
    u8 unk_96;
    u8 unk_97;
    u8 pad_98[0x1];
    u8 unk_99;
    u8 pad_9A[0x2];
    f32 unk_9C;
    f32 unk_A0;
    s32 unk_A4;
    s8 unk_A8;
    u8 pad_A9[0x3];
} Obj_00266390_a0;

typedef struct Obj_00267910_a0 {
    u8 pad_0[0x1c];
    void * unk_1C;
    u8 pad_20[0x10];
    Obj_00266390_a0 * unk_30;
} Obj_00267910_a0;

void func_0026A530(Obj_00266390_a0 *);
void func_002C8490(SceneEffectRender_30 *, void *);
void func_002C84A0(SceneEffectRender_30 *, s32);
s32 request_audio_resource_on_route(s32, s32, s32);
void sample_render_track_c_from_segment_chain(s32, void *, s32, f32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
void func_0026A8D0(u8 *);
extern f32 D_0042803C;
extern f32 D_004960D4[];

void func_0026AE20(Obj_00267910_a0 *arg0)
{
    s32 sp30[8];
    Obj_00266390_a0 *s0;
    s0 = arg0->unk_30;
    func_0026A530(s0);
    if ((s0->unk_A0 = s0->unk_A0 - D_0042803C) > 0.0f) {
        return;
    }
    sample_render_track_c_from_segment_chain(*((s32 *)(*((u8 **)(s0->unk_0 + 0x1C)) + 0xE8)), sp30, -1, 0.0f);
    func_002C8490(s0->unk_90, sp30);
    func_002C84A0(s0->unk_90, 0);
    s0->unk_A4 = request_audio_resource_on_route(1, 0x210E9, 0);
    set_audio_route_gain(s0->unk_A4, D_004960D4[0]);
    set_audio_route_state(s0->unk_A4, 0);
    s0->unk_A8 = 0;
    s0->unk_94 = 3;
    arg0->unk_1C = checked_callback(func_0026A8D0);
}
