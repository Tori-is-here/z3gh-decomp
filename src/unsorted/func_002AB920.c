#include "m2c_prelude.h"

typedef struct Command {
    u8 unknown_00[0x2C];
    s32 *arguments;
} Command;
extern f32 D_004960D0[];
extern s32 D_0055FA20[];
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145650(s32, s32, s32, s32);
extern void func_00145330(s32, s32, s32, s32, f32, f32, f32);

s32 func_002AB920(void *script, Command *command)
{
    switch (command->arguments[1]) {
    case 0:
        func_00145200(0, 0, D_004960D0[0]);
        if (!(D_004960D0[0] <= 0.0f))
            func_00145040(0, 0, 20, 0);
        break;
    case 1:
        if (!(D_004960D0[0] <= 0.0f)) {
            func_00145650(1, 0x11122233, 0, D_0055FA20[0]);
            func_00145330(1, 0x11122233, 0, 18, D_004960D0[0], 0.0f, 0.0f);
            D_0055FA20[0] = 18;
        }
        break;
    }
    return 1;
}
