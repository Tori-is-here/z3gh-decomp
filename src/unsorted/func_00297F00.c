#include "m2c_prelude.h"
typedef struct {
    s32 a;
    s16 b;
    s16 c;
    s8 d;
    u8 pad[15];
} Params;
extern Params D_old_00453E80;
extern M2C_UNK D_0055EC60[], D_0055EC8C[], D_0055EC98[], D_0055ECA4[];
extern u8 *D_0055EC64[];
extern u8 *D_0055ECC4[];
extern M2C_UNK D_004230F8[];
void func_002952A0(void *, void *, void *, void *, Params *, s32, s32, s32);
void func_002C72E0(void);
void advance_hyper_control_overlay_fade_in(void);
u8 *register_tcb(void (*)(void), s32, s32, s32, s32, void *);
void func_00297F00(void)
{
    s16 params[12] = {264, 5, -32768, -1, 521, 6, 0, -1, 255, 0, 0, 0};
    s32 *p;
    if (*((s8 *)(D_0055ECC4[0] + 0x11E6))) {
        ((Params *)params)->b = -0x7FFF;
        ((Params *)params)->d = -1;
    }
    func_002952A0(D_0055EC60, D_0055EC8C, D_0055EC98, D_0055ECA4, (Params *)params, 0x9200, 0x20000, 0x300000);
    func_002C72E0();
    D_0055EC64[0] = register_tcb(advance_hyper_control_overlay_fade_in, 0, 0x9001, 2, 0x20000, D_004230F8);
    p = (s32 *)(D_0055EC64[0] + 0x30);
    *((s32 *)(D_0055EC64[0] + 0x40)) = 0x41800000;
    if (*((s8 *)(D_0055ECC4[0] + 0x11E6))) {
        p[0] = 0;
        p[1] = 0x3DCCCCCD;
        p[2] = 0;
        p[3] = 0;
    } else {
        p[0] = 0;
        p[1] = 0x3E19999A;
        p[2] = 0x3E99999A;
        p[3] = 0;
    }
}
