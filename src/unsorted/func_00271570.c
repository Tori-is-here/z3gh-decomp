#include "m2c_prelude.h"

typedef struct Item {
    s32 kind;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 delay;
    u8 unknown_18[0x18];
} Item;

typedef struct Work {
    u8 unknown_000[0x5D];
    u8 flags;
    u8 unknown_05E[0xC2];
    Item items[3];
} Work;

extern Work *D_0042838C;

void func_00271570(s32 confirm)
{
    Item *first = &D_0042838C->items[0];
    Item *item;

    first->unknown_10 = 0;
    if (confirm == 0) {
        first->kind = D_0042838C->flags & 1 ? 19 : 23;
        first->unknown_08 = 0;
        first->delay = 0;
        item = &D_0042838C->items[1];
        item->kind = 12;
        item->unknown_0C = 1;
        item->unknown_08 = 0;
        item = &D_0042838C->items[2];
        item->unknown_10 = -1;
    } else {
        first->kind = D_0042838C->flags & 1 ? 16 : 20;
        first->unknown_08 = 0;
        first->delay = 1000;
        item = &D_0042838C->items[1];
        item->kind = D_0042838C->flags & 1 ? 18 : 22;
        item->unknown_0C = 0;
        item->unknown_08 = 0;
        item = &D_0042838C->items[2];
        item->kind = D_0042838C->flags & 1 ? 99 : 98;
        item->unknown_0C = 0;
        item->unknown_08 = 0;
        item->unknown_10 = -1;
    }
}
