#include "common.h"

typedef struct Interface {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    void (*release)(void *);
} Interface;

typedef struct Item {
    Interface *functions;
} Item;

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 kind;
    u8 pad_03;
    void *player;
    u8 pad_08[4];
    void *stream;
    u8 pad_10[4];
    Item *item;
    u8 pad_18[0x5C];
    void *handle;
    u8 pad_78[0x34];
    s8 unknown_AC;
} Object;

void func_00153988(void);
void func_001539A0(void);
void func_00159D00(void *, s32);
void func_00159D18(void *, s32);
void func_0016E4E8(void *, s32);
void func_0015A310(void *);
void func_0014FD78(void *);

void func_0015FAD0(Object *arg0)
{
    func_00153988();
    func_00159D00(arg0->stream, 0);
    func_00159D18(arg0->stream, 0);
    func_0016E4E8(arg0->stream, 1);
    func_0015A310(arg0->player);
    if (arg0->kind == 2) {
        Item *item = arg0->item;
        if (item != 0) {
            arg0->item = 0;
            item->functions->release(item);
        }
    }
    if (arg0->handle != 0)
        func_0014FD78(arg0->handle);
    arg0->item = 0;
    arg0->unknown_01 = 0;
    arg0->unknown_AC = 0;
    func_001539A0();
}
