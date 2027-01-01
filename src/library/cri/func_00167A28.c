#include "common.h"

typedef struct Info {
    s32 first;
    s32 size;
    s32 words[7];
} Info;

typedef struct File {
    s8 used;
    s8 unknown_01;
    s8 unknown_02;
    s8 pad_03;
    u32 size;
    s32 sectors;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    Info info;
} File;

extern const char D_0041AB30[];
extern const char D_0041AB58[];
extern const char D_0041AB80[];
extern const char D_0041ABB0[];
extern const char D_0041ABD8[];
extern char D_003C9E10[];
extern s32 D_003C9F58;

void func_001675D0(s32, const char *);
s32 func_00168B08(const char *, Info *);
void func_00168220(const char *, char *);
void format_deci2_debug_output(const char *, ...);
void func_001661B8(s32);
s32 func_00118B60(s32);
s32 func_00167600(Info *, const char *);
File *func_001679D0(void);
void func_00167A08(File *);

File *func_00167A28(const char *arg0, s32 arg1, s32 arg2)
{
    File *file;
    s32 kind;

    if (arg0 == NULL) {
        func_001675D0(0, D_0041AB30);
        return NULL;
    }
    if (arg2 != 0) {
        func_001675D0(0, D_0041AB58);
        return NULL;
    }
    file = func_001679D0();
    if (file == NULL) {
        func_001675D0(0, D_0041AB80);
        return NULL;
    }
    kind = func_00168B08(arg0, &file->info);
    if (file->info.size == 0) {
        func_00168220(arg0, D_003C9E10);
        if (D_003C9F58 != 2)
            format_deci2_debug_output(D_0041ABB0, D_003C9E10);
        func_001661B8(0x8300);
        func_00118B60(0);
        func_001661B8(0x8301);
        if (func_00167600(&file->info, D_003C9E10) == 0) {
            func_001675D0(0, D_0041ABD8);
            func_00167A08(file);
            return NULL;
        }
        file->unknown_01 = 0;
    } else {
        file->unknown_01 = 1;
    }
    file->sectors = (u32)(file->info.size + 2047) >> 11;
    file->used = 1;
    file->size = file->info.size;
    file->unknown_0C = 0;
    file->unknown_18 = 0;
    file->unknown_10 = 0;
    file->unknown_14 = 0;
    file->unknown_02 = 0;
    file->unknown_1C = 0;
    if (kind == 1)
        file->sectors = 0x7FFFFFFF;
    return file;
}
