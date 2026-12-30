#include "m2c_prelude.h"
extern s32 func_001ADEE0(void);
extern void (*D_0041F96C[])(void);
extern void (*D_0041F970[])(void);
extern u8 *D_00428160;
extern s32 D_00428164;
extern s8 D_0046A5CC[];
extern s8 D_0046A5D6[];
extern s16 D_0057E7F4[];
#define F(p,o) (*(f32 *)((p)+(o)))
#define I(p,o) (*(s32 *)((p)+(o)))
void func_001AF150(void)
{
    u8 *scene = D_00428160;
    s32 ready;
    F(scene, 0x8950) = F(scene, 0x894c);
    F(D_00428160, 0x894c) += F(D_00428160, 0x8930);
    if (!(F(D_00428160, 0x894c) <= 100000000.0f)) {
        I(D_00428160, 0x8950) = 0;
        F(D_00428160, 0x894c) = F(D_00428160, 0x8930);
    }
    ready = func_001ADEE0();
    if (!(F(scene, 0x894c) < 390.0f))
        ready = 1;
    if (!ready) {
        return;
    }
    switch (*((s16 *)(scene + 0x7e2))) {
    case 0:
        D_0041F96C[0]();
        break;

    case 1:
        D_00428164 = 2;
        D_0041F96C[0]();
        break;

    case 2:
        if (I(scene, 0x8944) >= 0) {
            if (D_0046A5CC[0] == 0) {
                if (I(scene, 0x8944) == D_0046A5D6[0])
                    D_00428164 = -1;
                else
                    D_00428164 = 1;
            } else
                D_00428164 = -1;
        } else {
            if (I(scene, 0x8940) < 0)
                D_00428164 = 0;
            else
                D_00428164 = 1;
        }
        D_0041F970[0]();
        break;

    case 5:
        if (D_0046A5CC[0] == 0 || D_0046A5CC[0] == 3) {
            D_00428164 = 2;
            D_0041F96C[0]();
        } else {
            if (D_0057E7F4[0] < 0)
                D_00428164 = 4;
            else if (I(scene, 0x8944) >= 0)
                D_00428164 = -1;
            else if (I(scene, 0x8940) < 0)
                D_00428164 = 0;
            else
                D_00428164 = 1;
            D_0041F970[0]();
        }
        break;
    }
}
