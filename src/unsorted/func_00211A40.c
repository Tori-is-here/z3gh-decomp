#include "m2c_prelude.h"

typedef struct Node { struct Node *next; struct Node *previous; s32 owner; void (*release)(struct Node *); u8 unknown_10[0xE]; s16 flags; } Node;
typedef struct Slot { u8 unknown_0000[0x9C]; void *block; u8 unknown_00A0[0x2048]; void *record; u8 unknown_20EC[0x54]; } Slot;
extern Slot D_0051E750[16];
extern Node D_0051E650, D_0051E6D0;
extern void release_pool_block(void *);
extern void set_record_word_0x38_to_minus_one(void *);
extern void *memset(void *, s32, u32);
extern void func_0021A570(s32, void *);
extern void func_0020CE20(s32);
extern void func_0020EFC0(Node *);
void func_00211A40(s32 slot)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        if (slot != -1 && slot != i)
            continue;
        {
            if (D_0051E750[i].block) {
                release_pool_block(D_0051E750[i].block);
                D_0051E750[i].block = 0;
            }
            if (D_0051E750[i].record) {
                set_record_word_0x38_to_minus_one(D_0051E750[i].record);
                D_0051E750[i].record = 0;
            }
        }
    }
    if (slot == -1) {
        Node *node;
        u8 setup[0x2C];

        for (node = D_0051E650.next; node != &D_0051E6D0; node = node->next) {
            if (node->flags & ~0x800) {
                node->owner = -1;
                if ((s32)node->release > 0)
                    node->release(node);
            }
        }
        for (node = D_0051E650.next; node != &D_0051E6D0; node = node->next) {
            if (node->owner == -1)
                func_0020EFC0(node);
        }
        memset(setup, 0, 0x2C);
        func_0021A570(0x10, setup);
        func_0020CE20(-1);
    }
}
