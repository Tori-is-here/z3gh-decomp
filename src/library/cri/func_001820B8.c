#include "common.h"

extern const char *volatile D_004394E8;
extern const char D_0041C990[];
extern u8 *D_00439540;

s32 func_00182190(void);
void func_00182208(void);
s32 func_00182230(u8 *);
void func_001823B0(s32, s32);
void func_0017FF08(void);
void func_00180588(void);
void func_00182250(u8 *);
void func_00182328(void);
void func_001823A8(u8 *);
void func_00182920(void);

s32 func_001820B8(s32 arg0, u8 *arg1)
{
    s32 result;
    D_004394E8 = D_0041C990;

    result = func_00182190();
    if (result != 0) {
        if (result == 0xFF03FF05)
            return result;
        for (;;) {
        }
    }
    func_00182208();
    func_001823B0(arg0, func_00182230(arg1));
    arg1 = D_00439540;
    func_0017FF08();
    func_00180588();
    func_00182250(arg1 + 0x17E0);
    func_00182328();
    func_001823A8(arg1);
    func_00182920();
    return 0;
}
