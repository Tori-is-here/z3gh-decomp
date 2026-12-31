#include "m2c_prelude.h"
typedef struct Actor { u8 unknown_0000[0x1350]; s32 side; } Actor;
typedef struct Scene { Actor *actor; u8 unknown_04[8]; s32 mode; u8 unknown_10[0x10]; s32 state; } Scene;
typedef struct Request { u8 unknown_00[6]; s8 side; } Request;
extern Scene *D_004284E8;
extern s32 D_0040F7F0[];
extern s32 func_002D2AB0(Request *);
extern s32 func_002D2A10(Request *);
extern s32 func_002D2870(Request *);
static inline s32 get_mode_flags(void)
{
    if (D_004284E8 != 0 && D_004284E8->mode >= 0 && D_004284E8->mode < 34)
        return D_0040F7F0[D_004284E8->mode];
    return 0;
}
static inline s32 check_side(Request *request)
{
    s32 result = -2;
    Scene *scene = D_004284E8;

    switch (scene->state) {
    case 2:
        if (scene->actor->side == request->side)
            result = 0;
        break;
    }
    return result;
}
s32 func_002D44B0(Request *request)
{
    s32 result = -3;
    s32 flags = get_mode_flags();

    if (flags & 2)
        result = -2;
    if (flags & 4)
        result = -2;
    switch (D_004284E8->mode) {
    case 17:
        result = func_002D2AB0(request);
        break;
    case 19:
        result = check_side(request);
        break;
    case 21:
        result = func_002D2A10(request);
        break;
    case 33:
        result = func_002D2870(request);
        break;
    }
    return result;
}
