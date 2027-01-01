#include "common.h"

typedef struct File {
    u8 pad_00[0xF];
    s8 wide;
    char name[0x100];
    s32 unknown_110;
    void *offset;
    u16 first;
    u16 sizes[1];
} File;

typedef struct WideFile {
    u8 pad_00[0xF];
    s8 wide;
    char name[0x100];
    s32 unknown_110;
    s32 offset;
    s32 first;
    s32 sizes[1];
} WideFile;

extern File *D_003B8D50[];

s32 func_00157220(s32, s32);
char *strncpy_00128990(char *, const char *, u32);

s32 func_001572C0(s32 arg0, s32 arg1, char *arg2, s32 *arg3, s32 *arg4, s32 *arg5)
{
    File *file;
    s32 result;
    s32 total;
    s32 i;

    result = func_00157220(arg0, arg1);
    if (result < 0) {
        *arg3 = 0;
        *arg4 = -1;
        *arg5 = -1;
        return result;
    }
    file = D_003B8D50[arg0];
    if (file->wide == 1) {
        s32 *sizes;
        total = ((WideFile *)file)->first;
        sizes = ((WideFile *)file)->sizes;
        for (i = 0; i < arg1; i++)
            total += sizes[i];
        *arg5 = sizes[arg1];
    } else {
        u16 *sizes;
        total = file->first;
        sizes = file->sizes;
        for (i = 0; i < arg1; i++)
            total += sizes[i];
        *arg5 = sizes[arg1];
    }
    strncpy_00128990(arg2, file->name, 0x100);
    *arg3 = file->unknown_110;
    *arg4 = file->offset + total;
    return result;
}
