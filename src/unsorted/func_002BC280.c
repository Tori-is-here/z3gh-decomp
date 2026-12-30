#include "m2c_prelude.h"

extern void *memcpy_001256A0(void *, const void *, u32);
extern u8 *g_mode_reset_word_004284C8;

void func_002BC280(s32 arg0, s32 *arg1)
{
    s32 buffer[8];
    u8 *base;
    s32 i;
    s32 j;
    s32 *entry;
    u8 *scan;
    base = g_mode_reset_word_004284C8 + (arg0 >> 1) * 0x1CC + 0x44;
    memcpy_001256A0(buffer, base + 0xBC, 0x20);
    i = 0;
    if (i < buffer[0]) {
        entry = buffer;
        do {
            j = 0;
            scan = base;
            do {
                if (*((s32 *)(scan + 0x30)) == entry[1]) {
                    entry[1] += 0x1000;
                }
                j++;
                scan += 4;
            } while (j < 7);
            i++;
            entry++;
        } while (i < buffer[0]);
    }
    memcpy_001256A0(arg1, buffer, 0x20);
}
