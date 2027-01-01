#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
} Object;

extern Object *D_003DEAE4[];
extern s32 D_003DEA78;

void func_00192010(s32 *);
void func_00192028(s32 *);

s32 func_0019BDC0(void)
{
    s32 counts[3];
    s32 lock[1];
    s32 i;
    s32 result;

    func_00192010(lock);
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;
    for (i = 0; i < 8; i++) {
        if (D_003DEAE4[i] != NULL) {
            s32 state = D_003DEAE4[i]->unknown_48;
            if (state == 0)
                result = 0;
            else if (state == 6 || state < 0)
                result = 2;
            else
                result = 1;
            counts[result]++;
        }
    }
    if (counts[1] != 0)
        result = 1;
    else
        result = counts[2] != 0 ? 2 : 0;
    D_003DEA78 = result;
    func_00192028(lock);
    return result;
}
