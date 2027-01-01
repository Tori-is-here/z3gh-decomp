#include "common.h"

s8 *func_0016BE08(void);
void func_0016BC30(s32, s32);
void func_0016BE80(void *);

extern s32 D_0041B738;
extern s32 D_0041B768;
extern s32 D_0041B790;

s8 *func_0016C3D0(s32 arg0, s32 arg1, s32 arg2)
{
    s8 *temp_v0;

    if (arg0 <= 0) {
        func_0016BC30(0, (s32)&D_0041B738);
        return 0;
    }
    if (arg2 != 0) {
        func_0016BC30(0, (s32)&D_0041B768);
        return 0;
    }
    temp_v0 = func_0016BE08();
    if (temp_v0 == 0) {
        func_0016BC30(0, (&D_0041B790));
        return 0;
    }
    func_0016BE80(temp_v0);
    return temp_v0;
}
