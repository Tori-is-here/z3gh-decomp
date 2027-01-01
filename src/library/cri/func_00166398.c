#include "common.h"

extern s32 D_003C7E08;
extern const char D_0041A720[];
extern const char D_0041A740[];

void func_001662A0(void);
void func_001662D8(void);
void func_0010CF48(const char *, ...);
s32 func_00111C50(s32, s64, s32);
s32 func_0010F9F0(s32, s32, s32);

s32 func_00166398(s32 arg0, s64 arg1, s32 arg2)
{
    s32 result;

    func_001662A0();
    {
        s32 zero = 0;
        if (D_003C7E08 == 1) {
            do {
                result = func_00111C50(arg0, arg1, arg2);
                if (result < 0)
                    func_0010CF48(D_0041A720, result);
            } while (zero);
        } else {
            result = func_0010F9F0(arg0, arg1, arg2);
            if (result < 0)
                func_0010CF48(D_0041A740, result);
        }
    }
    func_001662D8();
    return result;
}
