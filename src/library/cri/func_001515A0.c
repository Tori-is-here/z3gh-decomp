#include "common.h"

typedef struct Input {
    u8 *data;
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
    u8 pad_98[4];
    s16 kind;
} Player;

extern const u16 D_003B7680[];

s32 func_00162F08(void *);

void func_00151288(Player *);
void func_00151420(Player *);
void func_001515A0(Player *arg0)
{
    Input *input = &arg0->input;
    u8 *data = input->data;

    if (arg0->state == 1 && func_00162F08(arg0->decoder) == 0) {
        s32 count;
        s32 i;
        s16 *left;
        s16 *right;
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
                left[i] = D_003B7680[data[i * 2]];
                right[i] = D_003B7680[data[i * 2 + 1]];
            }
        } else {
            for (i = 0; i < count; i++) {
                left[i] = D_003B7680[data[i]];
            }
        }
        arg0->state = 2;
        arg0->samples = count;
        arg0->bytes = count * arg0->channels;
    }
    if (arg0->state == 2) {
        arg0->unknown_80(arg0->unknown_84, arg0->bytes, arg0->samples);
        arg0->state = 3;
    }
}
void func_00151748(Player *arg0)
{
    if (arg0->kind == 2)
        func_001515A0(arg0);
    else if (arg0->kind == 1)
        func_00151420(arg0);
    else
        func_00151288(arg0);
}
