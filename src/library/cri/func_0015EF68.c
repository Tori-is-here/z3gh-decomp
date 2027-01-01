#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Object;

void func_00163398(s32 *, s32 *, s32);
void func_001636D0(s32 *);
void func_00164A20(s32 *, s32);
void func_00169048(s32);
void func_00169078(s32);
void func_0016AB30(s32);
void func_0016AB60(s32);
extern s32 D_00418E00;
extern s32 D_00418E08;
extern s32 func_0015EF50;
extern s32 func_001690A8;
extern s32 func_0016BC18;

void func_0015EF68(Object *arg0)
{
    func_00164A20(&func_0015EF50, 0);
    func_00163398(&D_00418E00, &func_0016BC18, 0);
    func_00164A20(&func_0015EF50, 0);
    func_00163398(&D_00418E08, &func_001690A8, 0);
    func_001636D0(&D_00418E08);
    if (arg0 != NULL) {
        func_0016AB30(arg0->unknown_04);
        func_0016AB60(arg0->unknown_00);
        if (arg0->unknown_08 == 0) {
            func_00169048(0);
        } else {
            func_00169048(1);
        }
        if (arg0->unknown_0C == 0) {
            func_00169078(0);
            return;
        }
        func_00169078(1);
        return;
    }
    func_0016AB30(0);
    func_0016AB60(0);
    func_00169048(0);
    func_00169078(0);
}
