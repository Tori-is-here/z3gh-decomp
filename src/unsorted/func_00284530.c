#include "m2c_prelude.h"
s32 func_00145040(s32, s32, s32, s32 *);
s32 func_00145200(s32, s32, f32);
void func_0026D1F0(void);
s8 func_00282AE0(void *);
s8 func_00282AF0(void *);
void func_00282B00(void *, s8);
void func_00282B60(void *);
void func_00283A90(void *);
void func_002C1460(void);
extern u8 D_00586640[];
extern f32 D_004960D0[];
struct Obj_0027F8B0_a0;
extern void func_002849B0(struct Obj_0027F8B0_a0 *);
typedef void (*Transition)(struct Obj_0027F8B0_a0 *);
typedef struct { u8 *actor[2]; u8 retained[0x38]; f32 scale; } TransitionOwners;
typedef struct {
    s8 pad_0[0x4];
    s8 unk_4;
    s8 pad_5[0x1];
    u8 unk_6;
} S_state;

void func_00284530(u8 *arg0)
{
    u8 **p = (*((TransitionOwners **)(arg0 + 0x38)))->actor;
    S_state *state;
    unsigned char active;
    s32 i;
    u8 *flags = D_00586640;
    u8 **q = p;
    TransitionOwners *r;
    active = 0;
    i = 0;
    do {
        if (*((u16 *)(flags + 0xE)) & 0x1000) {
            state = (S_state *)(*((u8 **)(*q + 0x30)));
            switch (func_00282AF0(*q)) {
            case 4:
                active = 1;
                break;

            case 5:
                if (func_00282AE0(*q) == 1) {
                    state->unk_6 &= 0xF7;
                    func_00282B00(*q, 4);
                    func_00145200(0, 0, *D_004960D0);
                    if (!(*D_004960D0 <= 0.0f)) {
                        func_00145040(0, 0, 5, 0);
                    }
                }
                break;
            }
        }
        i++;
        flags += 0xB8;
        q++;
    } while (i < 2);
    if (active) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 5, 0);
        }
        i = 0;
        do {
            func_00282B60(*p);
            i++;
            p++;
        } while (i < 2);
        r = *((TransitionOwners **)(arg0 + 0x38));
        state = (S_state *)(arg0 + 0x30);
        func_00283A90(r);
        r->scale = 60.0f;
        switch (state->unk_4) {
        case 0:
            func_0026D1F0();
            break;

        case 1:
            func_002C1460();
            break;
        }

        *((Transition *)(arg0 + 0x1C)) = (func_002849B0 == 0) ? (0) : (func_002849B0);
        return;
    }
}
