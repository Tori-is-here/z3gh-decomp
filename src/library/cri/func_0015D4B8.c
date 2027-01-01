#include "common.h"

typedef struct Object {
    s32 unknown_00;
    u8 pad_04[0x7C];
    s8 *unknown_80;
    s8 *unknown_84;
} Object;

void func_00153988(void);
void func_0015BDC0(s8 *);
void func_001539A0(void);

void func_0015D4B8(Object *arg0)
{
    s8 *temp_a0;
    s8 *temp_v0;

    if (arg0 != NULL) {
        func_00153988();
        temp_v0 = arg0->unknown_80;
        if (temp_v0 != NULL) {
            func_0015BDC0(temp_v0);
        }
        temp_a0 = arg0->unknown_84;
        if (temp_a0 != NULL) {
            func_0015BDC0(temp_a0);
        }
        arg0->unknown_00 = 0;
        func_001539A0();
    }
}
