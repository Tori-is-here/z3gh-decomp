#include "common.h"

typedef struct Config {
    f32 rate;
    s32 unknown_04;
    s32 count;
} Config;

extern const char *volatile D_0043CDB8;
extern const char D_0041D238[];
extern const char D_0041D2D8[];
extern const char D_0041D300[];
extern const char D_0041D328[];
extern s32 D_003DD260;
extern s32 D_003DD264;
extern volatile s32 D_003DE8B4;

void func_0018B470(void);
void func_00157690(void);
void func_0016F4F8(void);
void func_0016EFC0(void);
void func_0016FD10(void);
s32 func_0018C578(void);
void func_00186170(s32);
void func_0018B740(const char *);
void func_00185EE0(Config *);
s32 func_001861C0(s32);
void func_00186018(Config *);
void func_0016B6E0(void);
void func_00185D08(void);
void func_0016B618(void (*)(void), s32);
void func_00188D98(void);
void func_00185E98(Config *);

void func_00185D20(Config *arg0)
{
    if (arg0 == NULL) {
        func_0018B740(D_0041D2D8);
        return;
    }
    D_0043CDB8 = D_0041D238;
    func_0018B470();
    arg0->count = arg0->count - 2 > 0 ? arg0->count - 2 : 0;
    if (D_003DD260 == 0) {
        func_00157690();
        func_0016F4F8();
        func_0016EFC0();
        func_0016FD10();
        if (func_0018C578() != 0) {
            func_00186170(-101);
            func_0018B740(D_0041D300);
        }
        func_00185EE0(arg0);
        D_003DE8B4 = 0;
        if (func_001861C0((s32)(arg0->rate * 1000.0f + 0.5)) != 0)
            func_0018B740(D_0041D328);
        D_003DD264 = 1;
        func_00186018(arg0);
        func_0016B6E0();
        func_0016B618(func_00185D08, 0);
        func_00188D98();
        func_00185E98(arg0);
    }
    D_003DD260++;
}
