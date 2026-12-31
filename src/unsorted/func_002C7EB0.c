/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/story/str_status.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"

typedef struct {
    u8 unknown_000[0x100];
    s16 loading;
} HandMotion;

typedef struct {
    u8 unknown_000[0x1C8];
    s32 unknown_1C8;
    u8 unknown_1CC[8];
    s32 loaded_slot;
    u8 unknown_1D8[0x100];
    void *request;
} MenuState;

extern HandMotion *D_00427A54;
extern MenuState *D_00427D24;

extern void *func_002C6CC0(s32 index, s32 costume);
extern void *queue_file_read_by_id(s32 id, s32, s32);

void *func_002C7EB0(s32 index, s32 costume, s32 slot)
{
    void *request;

    D_00427A54->loading = 1;
    switch (slot) {
    case 1:
        if (D_00427D24->unknown_1C8 == 1 && D_00427D24->loaded_slot == 2) {
        } else {
            func_002C6CC0(index, costume);
            D_00427D24->request = queue_file_read_by_id(0xE97, 0, 1);
            request = D_00427D24->request;
            D_00427D24->unknown_1C8 = 0;
        }
        D_00427D24->loaded_slot = 1;
        break;
    case 2:
        func_002C6CC0(index, costume);
        D_00427D24->request = queue_file_read_by_id(0xE97, 0, 1);
        request = D_00427D24->request;
        D_00427D24->loaded_slot = 2;
        D_00427D24->unknown_1C8 = 0;
        break;
    default:
        return 0;
    }
    return request;
}
