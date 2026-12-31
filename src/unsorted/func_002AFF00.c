#include "m2c_prelude.h"

typedef struct Progress {
    u8 unknown_0000[0x11F0];
    s16 records[7];
    u8 unknown_11FE[6];
    s8 best_result;
    u8 unknown_1205[0xB];
} Progress;

typedef struct Save {
    u32 clear_flags[32];
    Progress progress[38];
    u8 unknown_2ADE0[0x39];
    u8 item_counts[1];
} Save;

typedef struct Item {
    u8 limit;
    u8 unknown_01[0x27];
} Item;
typedef struct Tcb Tcb;

typedef struct Work {
    u8 unknown_000[8];
    Tcb *tcb;
    u8 unknown_00C[0xEC];
    s32 prize_count;
    s32 prize_kind_count;
    s32 prizes[4];
    s32 prize_kinds[4];
} Work;

extern Work *D_00428480;
extern s8 D_004C6F10[];
extern Save D_0049C020;
extern Item D_0049612D[];
extern char D_00426150[];
extern void func_002A8930(void);
extern void func_002A8AE0(void);
extern void func_002AF560(void);
extern Tcb *register_tcb(void *, void *, s32, s32, s32, void *);
extern void reset_fade_controller(void);

static inline u32 read_flag(s32 number)
{
    s32 shift = number % 16 * 2;

    return (D_0049C020.clear_flags[number / 16] & (3 << shift)) >> shift;
}

static inline void raise_flag(s32 number)
{
    Save *save = &D_0049C020;
    s32 word = number / 16;
    s32 shift = number % 16;
    u32 value;

    shift *= 2;
    value = read_flag(number);
    if (value < 3)
        value++;
    value <<= shift;
    save->clear_flags[word] |= value;
}

static inline void give_item(Save *save, s32 item)
{
    if (save->item_counts[item] < D_0049612D[item].limit) {
        Work *work = D_00428480;

        save->item_counts[item]++;
        work->prizes[work->prize_count] = item;
        work->prize_count++;
        work->prize_kinds[work->prize_kind_count] = 1;
    }
}

static inline void clear_marks(void)
{
    s16 *records = D_0049C020.progress[D_004C6F10[0]].records;
    s32 i;

    for (i = 0; i < 7; i++) {
        if (records[i] > 0)
            records[i] &= 0xFFF;
    }
}

static inline Progress *get_progress(Save *save)
{
    return &save->progress[D_004C6F10[0]];
}

/* Ends a story: raises its clear flag, gives the prize for the result and starts the prize screen. */
void func_002AFF00(void)
{
    Work *work;

    reset_fade_controller();
    clear_marks();
    func_002AF560();
    raise_flag(D_004C6F10[0]);
    func_002A8AE0();
    {
        s32 prizes[4] = {0x211, 0x212, 0x213, 0x214};
        Save *save = &D_0049C020;
        s32 index = get_progress(save)->best_result - 4;

        if (index >= 0)
            give_item(save, prizes[index]);
    }
    work = D_00428480;
    work->tcb = register_tcb(func_002A8930, NULL, 0x9500, 0x4000, 0, D_00426150);
}
