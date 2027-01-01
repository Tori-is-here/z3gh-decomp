#include "common.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
extern const char D_0041AEB8[];
extern const char D_0041AEE8[];
extern const char D_0041AF08[];
extern const char D_0041AF30[];
extern const char D_0041AF68[];
extern const char D_0041AF90[];
extern const char D_0041AFC8[];
extern const char D_0041AFF8[];
s32 func_00166398(s32, s64, s32);
s32 func_00166530(s32);
extern s32 (*D_003CA0EC)(s32, const char *, s32);
extern s32 D_003CA0F0;
typedef struct Info {
    s32 handle;
    s32 size;
} Info __attribute__((aligned(8)));
typedef struct File {
    s8 used;
    s8 unknown_01;
    s8 state;
    s8 pad_03;
    s32 pad_04;
    s64 size;
    s32 sectors;
    s32 unknown_14;
    s32 handle;
    s32 position;
    void *buffer;
    s32 count;
    s32 unknown_28;
    void *request;
} File;
extern const char D_0041B028[];
extern const char D_0041B050[];
extern const char D_0041B078[];
extern const char D_0041B0A8[];
extern const char D_0041B0D0[];
extern char D_003CA3D0[];
extern s32 D_003CA510;
extern s32 D_003CA514;
File *func_001696F8(void);
void func_0016A930(const char *, Info *);
void func_00169FC8(const char *, char *);
void format_deci2_debug_output(const char *, ...);
void func_001661B8(s32);
s32 func_001664C8(const char *, s32);
void func_00169730(File *);
void func_00169110(s32 arg0, const char *arg1)
{
    if (D_003CA0EC != NULL)
        D_003CA0EC(D_003CA0F0, arg1, arg0);
}
s64 func_00169478(const char *arg0)
{
    Info info;
    s64 size;
    s32 handle;
    if (arg0 == NULL) {
        func_00169110(0, D_0041AEB8);
        return 0;
    }
    func_0016A930(arg0, &info);
    if (info.size == 0) {
        func_00169FC8(arg0, D_003CA3D0);
        func_001661B8(0x4400);
        handle = func_001664C8(D_003CA3D0, 1);
        func_001661B8(0x4401);
        if (handle < 0) {
            if (D_003CA514 != 2)
                format_deci2_debug_output(D_0041AEE8, D_003CA3D0);
            func_00169110(0, D_0041AF08);
            return 0;
        }
        if (handle == 0x10004) {
            if (D_003CA514 != 2)
                format_deci2_debug_output(D_0041AF30);
            func_00169110(0, D_0041AF68);
            return 0;
        }
        if (handle == 0x13) {
            if (D_003CA514 != 2)
                format_deci2_debug_output(D_0041AF90);
            func_00169110(0, D_0041AF68);
            return 0;
        }
        func_001661B8(0x4600);
        func_00166398(handle, 0, 0);
        func_001661B8(0x4601);
        func_001661B8(0x4600);
        size = func_00166398(handle, 0, 2);
        func_001661B8(0x4601);
        if (size < 0) {
            func_00169110(0, D_0041AFC8);
            func_001661B8(0x4500);
            func_00166530(handle);
            func_001661B8(0x4501);
            return 0;
        }
        func_001661B8(0x5000);
        handle = func_00166530(handle);
        func_001661B8(0x5001);
        if (handle < 0) {
            func_00169110(0, D_0041AFF8);
            return 0;
        }
    } else
        size = info.size;
    return size;
}
File *func_00169750(const char *arg0, s32 arg1, s32 arg2)
{
    Info info = {0, 0};
    File *file;
    if (arg0 == 0) {
        func_00169110(0, D_0041B028);
        return 0;
    }
    if (arg2 != 0) {
        func_00169110(0, D_0041B050);
        return 0;
    }
    file = func_001696F8();
    if (file == 0) {
        func_00169110(0, D_0041B078);
        return 0;
    }
    func_0016A930(arg0, &info);
    if (info.size == 0) {
        func_00169FC8(arg0, D_003CA3D0);
        if (D_003CA514 == 0)
            format_deci2_debug_output(D_0041B0A8, arg0);
        file->size = func_00169478(arg0);
        if (file->size == 0)
            return 0;
        func_001661B8(0x4900);
        file->handle = func_001664C8(D_003CA3D0, D_003CA510);
        func_001661B8(0x4901);
        if (file->handle < 0) {
            func_00169110(0, D_0041B0D0);
            func_00169730(file);
            return 0;
        }
        file->unknown_01 = 0;
    } else {
        file->unknown_01 = 1;
        file->handle = info.handle;
        file->size = info.size;
    }
    file->position = 0;
    file->buffer = 0;
    file->count = 0;
    file->sectors = (file->size + 2047) >> 11;
    file->unknown_14 = 0;
    file->state = 0;
    file->used = 1;
    return file;
}
