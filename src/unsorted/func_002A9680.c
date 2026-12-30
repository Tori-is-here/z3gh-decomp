#include "m2c_prelude.h"

typedef struct Look { u8 unknown_00[0xC]; f32 scale; f32 light[3]; } Look;
typedef struct Slot { u8 unknown_0000[0x11E2]; s8 color; s8 costume; u8 unknown_11E4[0x2C]; } Slot;
typedef struct Roster { u8 unknown_00000[0x80]; Slot slots[38]; u8 unknown_2AEE0[0x10]; s8 character; } Roster;
typedef struct Task { u8 unknown_00[0x10]; s32 (*update)(); } Task;
extern Roster D_0049C020;
extern s8 D_004C6F10[];
extern Look D_0040EB40[];
extern f32 D_00427980;
extern u8 *D_0055FEC0[];
extern void set_render_source_vector(f32 *);
extern u8 *func_002A5070(s32, s32, s32, s32, s32, s32, s32);
extern void func_001F32F0(s32);
extern s32 func_002A4EB0(void *);
extern void func_002A4CE0(void *);
extern void func_002A47A0(void *, f32, s32, f32, s32);
extern s32 func_002A95D0();
static inline void clear(void *dest, u32 n)
{
    u8 *p;
    p = dest;
    if (p) {
        while (n--) {
            *p++ = 0;
        }
    }
}
static inline s32 model_number(s32 character)
{
    if (character < 0x16)
        return character;
    if (character < 0x1A)
        return character + 5;
    return character + 6;
}
static inline s32 update(Task *task)
{
    s32 number = model_number(*D_004C6F10);
    u8 *object = *D_0055FEC0;

    if (func_002A4EB0(object) == 0)
        return 3;
    task->update = 0;
    func_002A4CE0(object);
    func_002A47A0(object, 1.0f, number, 0.0f, 1);
    return 1;
}
s32 func_002A9680(Task *task)
{
    Roster *roster = &D_0049C020;
    s32 model = model_number(*D_004C6F10);
    Slot *slot = &roster->slots[roster->character];
    Look *look = &D_0040EB40[roster->character];
    f32 light[4] = {0};

    light[0] = look->light[0];
    light[1] = look->light[1];
    light[2] = look->light[2];
    set_render_source_vector(light);
    D_00427980 = look->scale;
    *D_0055FEC0 = func_002A5070(model, slot->color, slot->costume, 5, 0xF09, -1, 0xF0A);
    func_001F32F0(roster->character);
    task->update = func_002A95D0;
    return update(task);
}
