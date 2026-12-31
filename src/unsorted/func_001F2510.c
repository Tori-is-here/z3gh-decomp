#include "m2c_prelude.h"
s32 advance_pseudorandom_state(s32);
extern u8 D_00420D00[];
typedef struct {
    u8 signature[8];
    u8 unknown_08[4];
    s32 seed;
    u8 sums[16];
    u8 keys[16];
    u8 data[0xD690];
} SaveBuffer;

void func_001F2510(SaveBuffer *save)
{
    s32 count1;
    s32 index1;
    u8 *data1;
    u8 *data;
    s32 count;
    s32 index;
    u8 previous;

    memcpy(save, D_00420D00, sizeof(save->signature));
    save->seed = advance_pseudorandom_state(0x20) + 1;
    memset(save->sums, 0, sizeof(save->sums) + sizeof(save->keys));

    count1 = sizeof(save->data);
    data1 = save->data;
    index1 = 0;
    while (count1-- != 0) {
        save->keys[index1] += *data1++;
        index1 = (index1 + 1) & 0xF;
    }

    advance_pseudorandom_state(0x20);
    count = sizeof(save->keys) + sizeof(save->data);
    index = 0;
    data = save->keys;
    previous = 0;
    while (count-- != 0) {
        u8 value = *data;
        u8 random = advance_pseudorandom_state((previous & 0xF) + 8);
        s32 sum = value - previous; sum += random;

        previous = value;
        *data = sum;
        save->sums[index] += (u8)sum;
        index = (index + 1) & 0xF;
        data++;
    }
}
