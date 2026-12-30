#include "m2c_prelude.h"
extern u8 *g_render_data_base;
static inline s32 is_timed(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f;
}
static inline s32 frozen_side(u8 *render)
{
    return is_timed(render) ? *(s8 *)(render + 0x8AF3) : -1;
}
static inline s32 has_no_event(u8 *render)
{
    s32 event = *(s16 *)(render + 0x8984) != 0;
    return !event;
}
static inline s32 is_frozen(u8 *render, s32 side)
{
    s32 frozen = 0;
    if (side == frozen_side(render) && has_no_event(render))
        frozen = 1;
    return frozen;
}
static inline s32 is_halted(s32 side)
{
    u8 *render = g_render_data_base;
    s32 halted;
    if (!render)
        return 0;
    halted = 1;
    if (*(s32 *)(render + 0x892C) == 0 && !is_frozen(render, side))
        halted = 0;
    return halted;
}
typedef struct Part { u8 unknown_00[0x2C]; s32 flags; u8 unknown_30[9]; s8 kind; u8 unknown_3A[0x46]; } Part;
typedef struct Parts { Part parts[2]; s16 unknown_100, count; } Parts;
typedef struct Side { u8 unknown_00[0x14]; s32 current; u8 unknown_18[0x20]; s32 wanted; u8 unknown_3C[0x444]; } Side;
typedef struct Sides { u8 unknown_00[0x10]; Side sides[2]; } Sides;
typedef struct Motion { u8 unknown_000[0x550]; s32 state; } Motion;
typedef struct Character { u8 unknown_0000[0x650]; Motion motion; s32 unknown_0BA4; u8 unknown_0BA8[0x115]; s8 kind; u8 unknown_0CBE[0x103E]; s32 number; u8 unknown_1D00[0x330]; } Character;
extern Parts *D_00427A54;
extern Sides *D_00427A5C;
extern u8 *D_004279D0;
extern void func_002462C0(s32, s32);
extern void func_00245DA0(s32);
extern void func_002461D0(s32, s32);
extern void func_00244FC0(s32, s32);
extern void func_002452E0(s32);
extern void func_002450C0(s32);
extern void func_0020B530(s32, s32);
static inline void settle(Side *side, s32 i)
{
    if (side->current != -1 && side->current != side->wanted)
        return;
    func_002452E0(i);
}
void func_00247360(void)
{
    s32 i;
    for (i = 0; i < D_00427A54->count; i++) {
        Part *part = &D_00427A54->parts[i];
        Character *character = (Character *)(g_render_data_base + i * 0x2030 + 0x830);
        Side *side = (Side *)((u8 *)D_00427A5C + i * 0x480 + 0x10);
        Motion *motion = &character->motion;
        if (!(part->flags & 8))
            func_002461D0(i, character->kind);
        if (!(part->flags & 4))
            func_002462C0(i, 0);
        func_00245DA0(i);
        if (!is_halted(i)) {
            func_00244FC0(i, part->kind);
            if ((character->number == 0x46 && character->unknown_0BA4 == 4) || (character->number == 0x47 && character->unknown_0BA4 == 4)) {
                settle(side, i);
            }
            if ((*(s32 *)((u8 *)character + 0xB9C) == 0 && motion->state == 4) || (*(s32 *)((u8 *)character + 0xB9C) == 0x5B && motion->state == 4))
                func_002450C0(i);
            if (*(s32 *)(D_004279D0 + 0x88)) {
                if (i)
                    func_0020B530(0x400020, 1);
                else
                    func_0020B530(0x400010, 1);
            }
        }
    }
}
