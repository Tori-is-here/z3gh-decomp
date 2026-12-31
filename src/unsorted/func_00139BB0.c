#include "m2c_prelude.h"
typedef struct Order { s32 depth; struct Packet *packet; } Order;
typedef struct Vector { f32 x, y, z, w; } __attribute__((aligned(16))) Vector;
typedef struct State { Vector rows[30]; } State;
typedef struct Packet {
    s32 kind;
    s32 unknown_04;
    s32 unknown_08;
    void *source;
    s32 unknown_10;
    s32 flags;
    u32 changed_flags;
    s32 unknown_1C;
    f32 unknown_20;
    f32 unknown_24;
    f32 unknown_28;
    f32 unknown_2C;
    f32 unknown_30;
    f32 unknown_34;
    s32 unknown_38;
    s32 unknown_3C;
    s32 unknown_40;
    u8 unknown_44[8];
    s32 unknown_4C;
    s32 unknown_50;
    u64 unknown_58;
    u64 unknown_60;
    Vector color;
    State state;
    u8 unknown_260[0x10];
} Packet;
extern Packet *D_00427EA8;
extern s32 D_00427EB0;
extern Order *D_00427EB4;
extern s32 D_00428010, D_00428018, g_mode_render_state_word_a_00427920, g_mode_render_state_word_b_00427ED0, g_mode_render_context_reset_word_00427EB8;
extern s32 D_00427EE8, D_00427EDC, D_00427EE0, D_00427EE4, D_00427918, D_0042791C;
extern u32 D_00427ED4;
extern f32 D_00427924, D_00427928, D_0042792C, D_00427ED8, D_00427930;
extern u64 D_003A6BC0[2];
extern Vector D_003A6BE0[];
extern State D_00412480[];
extern void (*D_00434738[])(Packet *);
static inline void copy_state(State *target, State *source)
{
    asm volatile {
        addiu v1, zero, 7
        lqc2 vf1, 0(source)
        lqc2 vf2, 16(source)
    loop:
        addiu v1, v1, -1
        lqc2 vf3, 32(source)
        lqc2 vf4, 48(source)
        sqc2 vf1, 0(target)
        sqc2 vf2, 16(target)
        sqc2 vf3, 32(target)
        sqc2 vf4, 48(target)
        lqc2 vf1, 64(source)
        lqc2 vf2, 80(source)
        addiu source, source, 64
        addiu target, target, 64
        bnez v1, loop
        nop
        sqc2 vf1, 0(target)
        sqc2 vf2, 16(target)
    }
}
void func_00139BB0(void *source, f32 depth)
{
    Packet *packet = D_00427EA8;
    Order *order = &D_00427EB4[D_00427EB0];
    void (*callback)(Packet *);

    D_00427EB0++;
    order->depth = depth;
    order->packet = packet;
    packet->kind = -1;
    packet->unknown_04 = D_00428010;
    packet->unknown_08 = D_00428018;
    packet->source = source;
    if (D_00427ED4 != 0) {
        packet->flags = g_mode_render_state_word_a_00427920 | 0x80;
        packet->changed_flags = ~g_mode_render_state_word_a_00427920 & g_mode_render_state_word_b_00427ED0;
    } else {
        packet->flags = g_mode_render_state_word_a_00427920 & ~0x80;
        packet->changed_flags = ~packet->flags & g_mode_render_state_word_b_00427ED0 & ~0x80;
    }
    packet->unknown_1C = D_00427EE8 | g_mode_render_context_reset_word_00427EB8 << 1;
    packet->unknown_20 = D_00427ED4;
    packet->unknown_24 = D_00427924;
    packet->unknown_28 = D_00427928;
    packet->unknown_2C = D_0042792C;
    packet->unknown_30 = D_00427ED8;
    packet->unknown_34 = D_00427930;
    packet->unknown_38 = D_00427EDC;
    packet->unknown_3C = D_00427EE0;
    packet->unknown_40 = D_00427EE4;
    packet->unknown_4C = D_00427918;
    packet->unknown_50 = D_0042791C;
    packet->unknown_58 = D_003A6BC0[0];
    packet->unknown_60 = D_003A6BC0[1];
    packet->color = D_003A6BE0[0];
    copy_state(&packet->state, D_00412480);
    callback = D_00434738[0];
    if (callback)
        callback(packet);
    D_00427EA8 = packet + 1;
}
