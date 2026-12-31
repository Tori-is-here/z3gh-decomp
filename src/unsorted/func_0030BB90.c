#include "m2c_prelude.h"

typedef struct Task Task;

typedef struct Node {
    u8 unknown_00[0x30];
    f32 position[4];
} Node;

typedef struct Entry {
    s32 time;
    u8 unknown_04;
    u8 is_shown;
    u8 unknown_06;
    u8 unknown_07[3];
    s16 player;
    u8 unknown_0C[8];
} Entry;

typedef struct Board {
    u8 unknown_000[0x44];
    Node *node;
    u8 unknown_048[0x2A4];
    Entry entries[8];
} Board;

struct Task {
    u8 unknown_00[0x30];
    s32 time;
    s32 unknown_34;
    u8 unknown_38[0x10];
    Entry *entry;
};

extern Board *D_00428554;
extern f32 D_004960D0[];
extern s8 D_00584B92[];
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_0030BAE0(void *);
extern Task *register_tcb(void (*)(void *), s32, s32, s32, s32, const char *);
extern void retire_tcb_record(void *);

static inline void play_sound(s32 number)
{
    func_00145200(1, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(1, 0, number, NULL);
}

static inline void get_place(s32 rounds, s32 round, s32 index, f32 *x, f32 *y)
{
    f32 left = ((1 << rounds) - 1) * 100 + 400 + rounds * 5;
    f32 top = 50.0f + (f32)((rounds + 1) * 100 + 136);
    s32 i;

    left /= -2.0f;
    top /= 2.0f;
    if (y)
        *y = top - 64.0f - 50.0f - (f32)(round * 100);
    for (i = 1; i <= round; i++)
        left += 0.5f * (f32)((1 << (i - 1)) * 100);
    if (x)
        *x = 200.0f + left + (f32)(index * 100);
}

/* Puts the computer icons on the tournament board as the marker passes them. */
void func_0030BB90(Task *task)
{
    f32 left = D_00428554->node->position[0];
    s32 i;

    if (task->time++ % 10 == 1)
        play_sound(1);
    for (i = 0; i < 1 << D_00584B92[0]; i++) {
        Entry *entry = &D_00428554->entries[i];

        if (!entry->is_shown && entry->player == -1) {
            f32 x;

            get_place(D_00584B92[0], 0, i, &x, NULL);
            if (x - left <= 30.0f) {
                Task *icon = register_tcb(func_0030BAE0, 0, 0x3000, 0x200, 0x2000, "* TOUR CPU ICON *");

                icon->time = 0;
                icon->unknown_34 = 0;
                icon->entry = entry;
                entry->is_shown = 1;
                entry->unknown_06 = 1;
            } else {
                return;
            }
        }
    }
    retire_tcb_record(task);
}
