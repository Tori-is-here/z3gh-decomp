#include "m2c_prelude.h"
typedef struct Status { s16 unknown_00; s16 unknown_02; s16 unknown_04; s16 unknown_06; s16 unknown_08; s16 unknown_0A; s16 unknown_0C; s16 unknown_0E; s16 unknown_10; u8 unknown_12[0x52]; } Status;
typedef struct Slots { u8 unknown_000[0xF20]; s8 order[4]; } Slots;
typedef struct Data { u8 unknown_0000[0x8918]; s32 count; } Data;
extern u8 *D_00427A04;
extern Data *g_render_data_base;
extern void *memcpy(void *, const void *, u32);
extern void func_0021F000(void);
extern void func_0021F380(void);
extern void func_00243170(void);
extern void func_0021F0B0(void);
static inline s32 find_slot(s32 number)
{
    Slots *base = (Slots *)D_00427A04;
    s32 i;

    for (i = 0; i < g_render_data_base->count; i++) {
        if (base->order[i] == number)
            return i;
    }
    return -1;
}
static inline u8 *first_entry(u8 *base, s32 index)
{
    return index == -1 ? 0 : base + index * 0x1E0 + 0x110;
}
static inline void swap_slots(s32 a, s32 b, u8 *saved)
{
    u8 *base = D_00427A04;
    s32 first = *(s8 *)(base + a + 0xF20);
    u8 *from = first_entry(base, first);
    s8 *other = (s8 *)(base + b + 0xF20);
    u8 *to = first_entry(D_00427A04, *other);

    memcpy(saved, from + 0x4C, 100);
    memcpy(from + 0x4C, to + 0x4C, 100);
    memcpy(to + 0x4C, saved, 100);
    from = D_00427A04 + first * 0x1E0 + 0x8A0;
    to = D_00427A04 + *other * 0x1E0 + 0x8A0;
    memcpy(saved, from + 0x4C, 100);
    memcpy(from + 0x4C, to + 0x4C, 100);
    memcpy(to + 0x4C, saved, 100);
    *(s8 *)(base + a + 0xF20) = *other;
    *other = first;
}
void func_0021ECF0(void)
{
    Status saved[4];
    u8 buffer[100];
    s32 i;

    func_0021F000();
    for (i = 0; i < g_render_data_base->count; i++) {
        if (i != find_slot(i))
        {
            s32 slot = find_slot(i);

            swap_slots(i, slot, buffer);
        }
    }
    for (i = 0; i < g_render_data_base->count; i++)
        memcpy(&saved[i], first_entry(D_00427A04, i) + 0x4C, 100);
    func_0021F380();
    for (i = 0; i < 4; i++) {
        u8 *base = D_00427A04;
        u8 *entry = first_entry(base, i);

        saved[i].unknown_00 = 0;
        saved[i].unknown_06 = 0;
        saved[i].unknown_08 = 0;
        saved[i].unknown_0C = 100;
        saved[i].unknown_0E = 100;
        saved[i].unknown_10 = 0;
        memcpy(entry + 0x4C, &saved[i], 100);
        memcpy(base + i * 0x1E0 + 0x8A0 + 0x4C, &saved[i], 100);
    }
    func_00243170();
    func_0021F0B0();
}
