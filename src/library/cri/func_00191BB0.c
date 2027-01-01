#include "common.h"

typedef struct Params {
    s32 unknown_00;
    s32 unknown_04;
} Params;

typedef struct Library {
    u8 pad_00[0x190];
    Params params;
    s32 unknown_198;
    u8 pad_19C[0x14];
    u8 pad_1B0[0xC];
    u8 pad_1BC[0x48];
    s32 unknown_204[8];
} Library;

extern Library D_003DE8E0;
extern u8 D_003DEAA0[];
extern const u8 D_0041EC50[];

void func_0017CD68(void *, s32, s32);
void func_0017C8F8(void *, const void *, s32);
void func_00191D28(u8 *);
void func_0019E4F8(u8 *, s32);
void func_0018E8B0(u8 *);
void func_00191C70(Library *);
s32 func_001A00B0(void *, s32);

void func_00191BB0(Params *arg0)
{
    Library *library = &D_003DE8E0;
    s32 i;

    func_0017CD68(library, 0, 0x89);
    func_0017C8F8(library, D_0041EC50, 0x190);
    library->params = *arg0;
    library->unknown_198 = 0;
    func_00191D28(library->pad_19C);
    func_0019E4F8(library->pad_1B0, arg0->unknown_04);
    func_0018E8B0(library->pad_1BC);
    func_00191C70(library);
    for (i = 7; i >= 0; i--)
        library->unknown_204[i] = 0;
    if (func_001A00B0(D_003DEAA0, arg0->unknown_00) != 0)
        return;
}
