#include "m2c_prelude.h"
typedef struct {
    s32 mask;
    s32 pad;
    s16 values[4];
} Packet;
extern void dispatch_character_operation_callback(s32, Packet *);
extern void (*D_0041F960[])(void);
typedef struct {
    u8 pad0[0x8918];
    s32 count;
    u8 pad1[0x14];
    f32 step;
    u8 pad2[0x18];
    f32 time;
    f32 previous;
} State;
extern State *g_render_data_base;

void func_001B0650(void)
{
    Packet packet;
    s32 i;
    State *temp_s0 = g_render_data_base;
    if (!(*(f32 *)((u8 *)temp_s0 + 0x894C) <= 0.0f)) {
        packet.mask = 0;
        for (i = 0; i < temp_s0->count; i++) {
            packet.mask |= 1 << i;
            packet.values[i] = 1;
        }
        dispatch_character_operation_callback(0, &packet);
    }
    *(f32 *)((u8 *)g_render_data_base + 0x8950) = *(f32 *)((u8 *)g_render_data_base + 0x894C);
    *(f32 *)((u8 *)g_render_data_base + 0x894C) = *(f32 *)((u8 *)g_render_data_base + 0x894C) + *(f32 *)((u8 *)g_render_data_base + 0x8930);
    if (!(*(f32 *)((u8 *)g_render_data_base + 0x894C) <= 100000000.0f)) {
        *(f32 *)((u8 *)g_render_data_base + 0x8950) = 0.0f;
        *(f32 *)((u8 *)g_render_data_base + 0x894C) = *(f32 *)((u8 *)g_render_data_base + 0x8930);
    }
    if (!(*(f32 *)((u8 *)temp_s0 + 0x894C) < 120.0f)) {
        D_0041F960[0]();
    }
}
