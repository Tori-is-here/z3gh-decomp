#include "common.h"

typedef struct Object {
    s32 unknown_00;
    u8 *unknown_04;
    u32 unknown_08;
    s32 unknown_0C;
} Object;

extern const u8 D_0041F118[];

s32 func_001A1E78(u8 *);
s32 memcmp(const void *, const void *, u32);
s32 func_001A22E0(Object *, s32 *, s32 *);

s32 func_001A1EF8(Object *arg0, s32 *arg1)
{
    s32 major;
    s32 minor;
    u8 *header;

    *arg1 = 0;
    header = arg0->unknown_04 + 0x20;
    if (func_001A1E78(arg0) == 1)
        return 0;
    if (arg0->unknown_08 < 0x800) {
        arg0->unknown_00 = -1;
        return 0;
    }
    if (memcmp(header, D_0041F118, 24) != 0) {
        arg0->unknown_00 = -1;
        return 0;
    }
    arg0->unknown_00 = 2;
    if (func_001A22E0(arg0, &major, &minor) == 0)
        return 0;
    arg0->unknown_0C = major * 100 + minor;
    *arg1 = 1;
    return 1;
}
