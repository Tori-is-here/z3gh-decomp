#include "common.h"

void ADXERR_CallErrFunc1(s8 *);
void func_0015A310(u8 *);
void func_0015E0B8(void *);
void func_0016B0C0(void *);
void func_0015FAD0(void *);

extern s32 (*D_003C7974)(void *);
extern s8 D_00418F10;

void adxt_stop(void *arg0)
{
    void **temp_v0;
    void *temp_a0;

    if (arg0 == 0) {
        ADXERR_CallErrFunc1(&D_00418F10);
        return;
    }
    if (D_003C7974 != 0) {
        func_0015A310((*(u8 **)((u8 *)arg0 + 4)));
        D_003C7974(arg0);
    }
    temp_a0 = (*(void **)((u8 *)arg0 + 8));
    if (temp_a0 != 0) {
        func_0015E0B8(temp_a0);
    }
    if ((*(s8 *)((u8 *)arg0 + 2)) == 4) {
        func_0016B0C0((*(void **)((u8 *)arg0 + 0x94)));
        temp_v0 = (*(void ***)((u8 *)arg0 + 0x14));
        if (temp_v0 != 0) {
            (*(void (**)(void **))((u8 *)*temp_v0 + 0x14))(temp_v0);
        }
    }
    func_0015FAD0(arg0);
}
