#include "common.h"

typedef struct Slot {
    void *unknown_00;
    s32 used;
    const char *unknown_08;
    u8 pad_0C[0x10];
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
    u8 pad_28[0x10];
    void (*unknown_38)(void);
    struct Slot *self;
} Slot;

extern Slot D_003D4168[256];
extern u8 D_003D4130[];
extern const char D_0041C348[];

void func_0016F4D8(void);
void func_0016EF58(void);
void func_0016F6E8(Slot *);
void func_0016EF70(void);

Slot *func_0016F5A0(s32 arg0, s32 arg1, s32 arg2)
{
    s32 i;
    Slot *slot;

    func_0016EF58();
    for (i = 0; i < 256; i++) {
        if (D_003D4168[i].used == 0)
            break;
    }
    if (i == 256)
        slot = NULL;
    else {
        slot = &D_003D4168[i];
        slot->used = 1;
        slot->unknown_00 = D_003D4130;
        slot->unknown_1C = arg0;
        slot->unknown_20 = arg1;
        slot->unknown_24 = arg2;
        slot->unknown_08 = D_0041C348;
        slot->unknown_38 = func_0016F4D8;
        slot->self = slot;
        func_0016F6E8(slot);
    }
    func_0016EF70();
    return slot;
}
