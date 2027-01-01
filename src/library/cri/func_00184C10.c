#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C];
    s32 unknown_1C;
    u8 pad_20[0x38];
    volatile s32 unknown_58;
    u8 pad_5C[0x20];
    volatile s32 unknown_7C;
    void *unknown_80;
    u8 pad_84[4];
    s32 unknown_88;
    u8 pad_8C[0x30];
    void *unknown_BC;
} Object;

typedef struct Frame {
    s32 unknown_00;
    u8 pad_04[0x28];
    volatile s32 unknown_2C;
    u8 pad_30[0x18];
    void *unknown_48;
} Frame;

void func_00184D70(Object *, Frame *);
void func_00184DC0(Object *);
void func_00184E38(Object *, s32, Frame *);
s32 func_00185128(Object *, s32);
void func_001851D0(Object *, s32);
void func_00185218(Object *, s32);
s32 func_001855C0(Object *);
s32 func_00187CA8(Object *);
s32 func_00188190(Object *);
void func_0018B740(const char *);
void func_0019C9D0(s32, volatile s32 *);
s32 func_0019CA88(s32, s32);

extern const char D_0041D070[];

void func_00184C10(Object *arg0, Frame *arg1)
{
    s32 frame[2];
    s32 handle;
    s32 i;
    s32 count;

    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041D070);
        arg1->unknown_00 = 0;
        return;
    }
    handle = func_00187CA8(arg0);
    func_0019C9D0(handle, frame);
    if (frame[0] == 0) {
        arg1->unknown_00 = 0;
        return;
    }
    if (arg0->unknown_58 == 0) {
        count = arg0->unknown_1C;
        i = 0;
        do {
            if (i < count) {
                i++;
                if (func_001855C0(arg0) == 1) {
                    func_0019CA88(handle, frame[0]);
                    arg0->unknown_88++;
                    func_0019C9D0(handle, frame);
                    continue;
                }
            }
            break;
        } while (1);
    }
    if (frame[0] != 0) {
        arg0->unknown_80++;
        arg0->unknown_7C = frame[0];
        func_001851D0(arg0, *(volatile s32 *)&frame[0]);
        func_00184E38(arg0, frame[0], arg1);
        func_00185218(arg0, frame[0]);
        func_00184D70(arg0, arg1);
        func_00184DC0(arg0);
        arg1->unknown_48 = func_00185128(arg0, frame[0]);
        arg0->unknown_BC = arg1->unknown_2C;
    } else
        arg1->unknown_00 = 0;
}
