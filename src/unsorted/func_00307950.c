#include "m2c_prelude.h"

extern u8 *D_00428554;
extern s8 D_0057E940[], D_00584B92[];
extern s16 D_00422B30[];
extern s32 D_0040E5C0[];
typedef struct Light { u8 unknown_00[0x10]; f32 direction[3]; } Light;
extern Light D_0040EB40[];
extern s32 queue_file_read_by_id(s32, u8 *, s32);
extern s32 func_00289EF0(s32, s32, s32, s32);
extern void set_render_source_vector(f32 *);
extern s32 func_002A5070(s32, s32, s32, s32, s32, s32, s32);
extern void func_001F3620(s32, s32);
#define W(o) (*(s32 *)(D_00428554 + (o)))
void func_00307950(s32 task)
{
    W(0x8) = queue_file_read_by_id(0x10804, 0, 0);
    W(0xC) = queue_file_read_by_id(0x10805, 0, 0);
    W(0x14) = queue_file_read_by_id(0x10802, 0, 0);
    W(0x10) = queue_file_read_by_id(0x10803, 0, 0);
    func_00289EF0(0x3000, 2, 0x11402000, 0);
    W(0x4C) = task;
    W(0x74) = 0;
    if (*D_0057E940 != 1) {
        if (W(0x4C) != 0) {
            s32 number = -1;
            s32 character = -1;
            s32 best = 0;
            s32 i;
            u8 *entry = D_00428554;
            for (i = 0; i < 1 << *D_00584B92; i++, entry += 0x14) {
                if (*(s16 *)(entry + 0x2F6) >= 0 && *(s8 *)(entry + 0x2F3) > best) {
                    number = *(s16 *)(entry + 0x2F4);
                    best = *(s8 *)(entry + 0x2F3);
                    character = D_00422B30[number];
                }
            }
            {
                Light *light = &D_0040EB40[number];
                f32 direction[4] = {0};
                direction[0] = light->direction[0];
                direction[1] = light->direction[1];
                direction[2] = light->direction[2];
                set_render_source_vector(direction);
            }
            W(0x74) = func_002A5070(character, 0, 0, 4, D_0040E5C0[number], -1, 0xF0A);
        }
    }
    func_001F3620(5, 0);
}
