#include "m2c_prelude.h"
void func_0029F170(s32);
void func_0029F180(s32);
typedef struct { u8 pad[0x11C0]; u8 vec[16]; s32 value; u8 tail[0x3C]; } Entry;
typedef struct { u8 pad[0x80]; Entry entries[38]; u8 rest[0x10]; s8 selector; } State;
typedef struct { u8 vec[16]; s32 value; } Source;
extern State D_0049C020;
extern s32 D_004C722C[];
extern Source D_0055FA60;
void func_002B0940(void)
{
    State *base;
    State *base2;
    Source *source;
    Entry *entry;
    Entry *entry2;
    u8 *src;
    u8 *dst;
    s32 value;
    base = &D_0049C020;
    base2 = base;
    entry = &base->entries[base2->selector];
    source = &D_0055FA60;
    value = source->value;
    entry2 = entry;
    src = source->vec;
    dst = entry2->vec;
    asm volatile {
        lqc2 vf1, 0(src)
        sqc2 vf1, 0(dst)
    }
    entry2->value = value;
    func_0029F180(-1);
    func_0029F170(-1);
    D_004C722C[0] = 0;
}
