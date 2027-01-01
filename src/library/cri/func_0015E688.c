#include "common.h"

extern const char D_00418DB0[];

typedef struct Object {
    s8 unknown_00;
    s8 state;
    s8 unknown_02;
    s8 pad_03[5];
    void *file;
    s32 left;
    s32 size;
    s32 sectors;
    u8 pad_18[0x2D];
    s8 unknown_45;
    s8 unknown_46;
    s8 unknown_47;
    s8 unknown_48;
    s8 unknown_49;
    u8 pad_4A[6];
    const char *name;
    s32 unknown_54;
} Object;

void func_00163C20(void *);
void func_001713C0(void);
void func_001713D8(void);
void *func_001638D0(const char *, s32, s32);
void func_001555F8(const char *, const char *);
s32 func_00163D00(void *, s32, s32);
s32 func_00163C98(void *);
void func_0015E158(Object *, s32);
void func_0015E348(Object *);

void func_0015E688(Object *arg0)
{
    if (arg0->unknown_02 == 0) {
        if (arg0->unknown_48 == 1) {
            arg0->unknown_48 = 0;
            if (arg0->unknown_47 == 0)
                arg0->state = 1;
        }
        if (arg0->unknown_46 == 1) {
            void *file = arg0->file;
            if (file != NULL) {
                arg0->file = NULL;
                func_00163C20(file);
            }
            arg0->unknown_46 = 0;
            arg0->unknown_49 = 0;
        }
        func_001713C0();
        if (arg0->unknown_45 == 1) {
            arg0->unknown_49 = 1;
            func_001713D8();
            if (arg0->file == NULL) {
                s32 sectors;
                arg0->file = func_001638D0(arg0->name, arg0->unknown_54, 0);
                if (arg0->file == NULL) {
                    func_001555F8(D_00418DB0, arg0->name);
                    arg0->state = 4;
                    arg0->unknown_49 = 0;
                    arg0->unknown_45 = 0;
                    return;
                }
                func_00163D00(arg0->file, 0, 2);
                sectors = func_00163C98(arg0->file);
                func_00163D00(arg0->file, 0, 0);
                {
                    s32 size = sectors << 11;
                    if (arg0->size == 0x7FFFF800) {
                        arg0->size = size;
                        arg0->sectors = sectors;
                    } else {
                        if (sectors < arg0->left)
                            arg0->left = sectors;
                        if (sectors < arg0->sectors + arg0->left) {
                            arg0->sectors = sectors - arg0->left;
                            arg0->size = arg0->sectors << 11;
                        }
                    }
                }
                func_0015E158(arg0, 0);
                arg0->unknown_45 = 0;
            }
        } else {
            func_001713D8();
        }
        if (arg0->unknown_47 == 1)
            arg0->unknown_47 = 0;
    }
    if (arg0->state == 2 && arg0->unknown_49 == 1)
        func_0015E348(arg0);
}
