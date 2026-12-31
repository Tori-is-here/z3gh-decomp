#include "m2c_prelude.h"

typedef struct Entry {
    u8 unknown_00[4];
    s8 state;
    u8 unknown_05[2];
    s8 depth;
    u8 unknown_08[4];
    f32 x, y;
} Entry;

typedef struct Board {
    void *files[2];
    u8 unknown_008[0x10];
    void *more_files[3];
    u8 unknown_024[0x24];
    s32 mode;
    u8 unknown_04C[8];
    f32 time;
    u8 unknown_058[0x10];
    s32 is_over;
    u8 unknown_06C[0x280];
    Entry entries[32];
} Board;

extern Board *D_00428554;
extern u8 D_00584B90[], D_00584B91[], D_00584B92[];
extern s8 D_0046A5CB[], D_0046A5D6[], D_00584B93[];
extern Entry D_00584910[];
extern const char D_004274B8[];
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);
extern void *memcpy(void *, const void *, u32);
extern void *queue_file_read_by_id(s32, void *, s32);
extern void func_00308280(s32);
extern s32 func_003089C0(s32);
extern void func_00308740(void);
extern void func_00308C60(void);

static inline void get_position(f32 *x, f32 *y, s32 index, s32 depth)
{
    s32 levels = *(s8 *)D_00584B92;
    f32 left = ((1 << levels) - 1) * 100 + 400 + levels * 5;
    f32 top = 50.0f + ((levels + 1) * 100 + 136);
    s32 i;

    left /= -2.0f;
    top /= 2.0f;
    if (y)
        *y = top - 64.0f - 50.0f - depth * 100;
    for (i = 1; i <= depth; i++)
        left += (1 << (i - 1)) * 100 * 0.5f;
    if (x)
        *x = 200.0f + left + ((1 << depth) * 100) * (index >> depth);
}

/* Static in the original: func_00310810 relies on the registers that it leaves alone. */
static void func_00307C80(void)
{
    s32 i;

    for (i = 0; i < 1 << *(s8 *)D_00584B92; i++) {
        Entry *entry;

        if (i == *(s8 *)D_00584B90 || i == *(s8 *)D_00584B91)
            continue;
        entry = &D_00428554->entries[i];
        if (entry->state == 1)
            get_position(&entry->x, &entry->y, i, entry->depth);
        if (entry->state == 4)
            entry->state = 5;
        if (entry->state == 5)
            get_position(&entry->x, &entry->y, i, 0);
    }
}

/* Creates the tournament board and asks for its files; goes on with a saved tournament if there is one. */
void func_00310810(s32 number)
{
    D_00428554 = allocate_pool_block(0x56C, 0, D_004274B8, 909);
    memset(D_00428554, 0, 0x56C);
    D_00428554->files[1] = queue_file_read_by_id(0x107FF, NULL, 0);
    D_00428554->files[0] = queue_file_read_by_id(0x107FE, NULL, 0);
    D_00428554->more_files[0] = queue_file_read_by_id(0xF92, NULL, 0);
    D_00428554->more_files[1] = queue_file_read_by_id(0xF93, NULL, 0);
    D_00428554->more_files[2] = queue_file_read_by_id(0xF94, NULL, 0);
    if (number == 0xFF) {
        D_00428554->mode = 0;
        func_00308C60();
    } else {
        D_00428554->mode = 3;
        memcpy(D_00428554->entries, D_00584910, sizeof(D_00428554->entries));
        func_00308280(number);
        D_0046A5D6[0] = D_00584B93[0];
        if (func_003089C0(0) == 5) {
            func_00308740();
            D_0046A5CB[0]++;
            func_00307C80();
            D_00428554->is_over = 1;
        }
    }
    D_00428554->time = 5.0f;
}
