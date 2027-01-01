#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    u8 pad_14[0xF4];
    s64 unknown_108;
    s64 unknown_110;
    s64 unknown_118;
    s64 unknown_120;
    s64 unknown_128;
    s64 unknown_130;
    s64 unknown_138;
    s64 unknown_140;
    s64 unknown_148;
    s64 unknown_150;
    s64 unknown_158;
    s64 unknown_160;
    s64 unknown_168;
    s64 unknown_170;
    s64 unknown_178;
    s64 unknown_180;
    s64 unknown_188;
    s32 unknown_190;
    s32 unknown_194;
    s32 unknown_198;
    s32 unknown_19C;
    s32 unknown_1A0;
    s32 unknown_1A4;
    s32 unknown_1A8;
    s32 unknown_1AC;
    s32 unknown_1B0;
    s32 unknown_1B4;
    s32 unknown_1B8;
} Object;

void *memset(void *, s32, u32);
void func_001A0990(Object *);
void func_001A1040(void);

void func_001A08B0(Object *arg0)
{
    memset(arg0, 0, sizeof(Object));
    arg0->unknown_00 = 1;
    arg0->unknown_04 = 0;
    arg0->unknown_08 = 0;
    arg0->unknown_0C = 1;
    arg0->unknown_10 = 10;
    func_001A0990(arg0);
    arg0->unknown_108 = 0;
    arg0->unknown_110 = 1;
    arg0->unknown_118 = 0;
    arg0->unknown_120 = 1;
    arg0->unknown_128 = 0;
    arg0->unknown_130 = 1;
    arg0->unknown_138 = 16683;
    arg0->unknown_140 = 1000000;
    arg0->unknown_148 = 200000;
    arg0->unknown_150 = 1000000;
    arg0->unknown_158 = 0;
    arg0->unknown_160 = 1000000;
    arg0->unknown_168 = 0;
    arg0->unknown_170 = 1000000;
    arg0->unknown_178 = -1;
    arg0->unknown_180 = 0;
    arg0->unknown_188 = 0;
    arg0->unknown_190 = 0;
    arg0->unknown_194 = 0;
    arg0->unknown_198 = 0;
    arg0->unknown_19C = 0;
    arg0->unknown_1A0 = 0;
    arg0->unknown_1A4 = 0;
    arg0->unknown_1A8 = 0;
    arg0->unknown_1AC = 0;
    arg0->unknown_1B0 = 0;
    arg0->unknown_1B4 = 0;
    arg0->unknown_1B8 = 0;
    func_001A1040();
}
