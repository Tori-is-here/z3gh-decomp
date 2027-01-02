#include "common.h"

typedef struct Input {
    u16 *data;
    s32 limit;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s16 *output;
    s32 size;
    s32 stride;
    s32 position;
    s32 left;
} Input;

typedef struct Player {
    s32 unknown_00;
    s32 state;
    void *decoder;
    u8 pad_0C[2];
    s8 channels;
    u8 pad_0F[0x39];
    Input input;
    s32 unknown_70;
    u8 pad_74[4];
    s32 (*unknown_78)(s32, s32 *, s32 *, s32 *);
    s32 unknown_7C;
    void (*unknown_80)(s32, s32, s32);
    s32 unknown_84;
    u8 pad_88[8];
    s32 samples;
    s32 bytes;
} Player;

static __inline__ u16 swap(u16 value) { return (value << 8) | (value >> 8); }

s32 func_00162F08(void *);

void func_001509C8(Player *arg0)
{
    Input *input = &arg0->input;
    u16 *data = input->data;

    if (arg0->state == 1 && func_00162F08(arg0->decoder) == 0) {
        s32 count;
        s32 i;
        s16 *left;
        s16 *right;
        u32 wide;
        arg0->unknown_78(arg0->unknown_7C, &input->position, &input->left, &arg0->unknown_70);
        count = input->size - input->position;
        if (input->left < count)
            count = input->left;
        if (input->limit < count)
            count = input->limit;
        left = input->output + input->position;
        if (arg0->channels == 2) {
            right = input->output + (input->stride + input->position);
            for (i = 0; i < count; i++) {
                left[i] = swap(data[i * 2]);
                right[i] = swap(data[i * 2 + 1]);
            }
        } else {
            for (i = 0; i < count; i++) {
                wide = i * 2 + (u32)data;
                wide = *(u16 *)wide;
                left[i] = (wide >> 8) | (wide << 8);
            }
        }
        arg0->state = 2;
        arg0->samples = count;
        arg0->bytes = count * arg0->channels * 2;
    }
    if (arg0->state == 2) {
        arg0->unknown_80(arg0->unknown_84, arg0->bytes, arg0->samples);
        arg0->state = 3;
    }
}
