#include "common.h"

typedef struct Object {
    u8 pad_00[8];
    s32 unknown_08;
    u8 pad_0C[0x34];
    s32 unknown_40;
    u8 pad_44[0x31];
    s8 unknown_75;
    s8 unknown_76;
    u8 pad_77[0x11];
    s32 unknown_88;
    u8 pad_8C[0x208];
    s32 unknown_294;
} Object;

void func_0018B740(const char *);
void func_00185CF8(void);
s32 func_00183F28(Object *);
void func_0018B2B0(Object *);
void func_00189980(Object *);
s32 func_00189900(Object *);
void func_00189960(Object *);
void func_00185900(Object *);
void func_001867B8(Object *);
void func_00186550(Object *);
void func_00186B00(Object *, s32);
void func_0018B068(s32 *, s32);
void func_0018AEE0(s32 *);

extern const char D_0041D4D0[];
extern const char D_0041D500[];

void func_001866C0(Object *arg0)
{
    func_00185CF8();
    if (arg0->unknown_40 != 0) {
        if (func_00183F28(arg0) != 0) {
            func_0018B740(D_0041D4D0);
            return;
        }
        func_0018B2B0(arg0);
        func_00189980(arg0);
        if (func_00189900(arg0) != 0) {
            func_0018B740(D_0041D500);
            return;
        }
        func_00189960(arg0);
        func_00185900(arg0);
    }
    func_001867B8(arg0);
    func_00186550(arg0);
    func_00186B00(arg0, arg0->unknown_76);
    func_0018B068(&arg0->unknown_294, 1);
    func_0018AEE0(&arg0->unknown_294);
    arg0->unknown_88 = 0;
    arg0->unknown_75 = 0;
    arg0->unknown_08 = 1;
}
