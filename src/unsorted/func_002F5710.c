#include "m2c_prelude.h"

M2C_UNK memset_00125858();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
extern void *D_00428538;

void func_002F5710(void)
{
    s8 *p;
    s32 t;
    p = D_00428538;
    if (p == 0) {
        return;
    }
    if (*((s32 *)(p + 0x50)) != 0) {
        release_file_work_reference(*((s32 *)(p + 0x5C)));
        *((s32 *)(p + 0x50)) = 0;
        *((s32 *)(p + 0x5C)) = 0;
    } else {
        t = *((s32 *)(p + 0x5C));
        if (t != 0) {
            release_file_request(t, 0);
            *((s32 *)(p + 0x5C)) = 0;
        }
    }
    if (*((s32 *)(p + 0x54)) != 0) {
        release_file_work_reference(*((s32 *)(p + 0x60)));
        *((s32 *)(p + 0x54)) = 0;
        *((s32 *)(p + 0x60)) = 0;
    } else {
        t = *((s32 *)(p + 0x60));
        if (t != 0) {
            release_file_request(t, 0);
            *((s32 *)(p + 0x60)) = 0;
        }
    }
    if (*((s32 *)(p + 0x58)) != 0) {
        release_file_work_reference(*((s32 *)(p + 0x64)));
        *((s32 *)(p + 0x58)) = 0;
        *((s32 *)(p + 0x64)) = 0;
    } else {
        t = *((s32 *)(p + 0x64));
        if (t != 0) {
            release_file_request(t, 0);
            *((s32 *)(p + 0x64)) = 0;
        }
    }
    memset_00125858(D_00428538, 0, 0x68);
    D_00428538 = 0;
}
