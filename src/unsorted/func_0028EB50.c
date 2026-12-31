#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Save {
    struct {
        s8 values[8];
    } signature;

    s32 unknown_08;
    s32 unknown_0C;

    struct {
        s8 values[16];
    } unknown_10;

    struct {
        s8 values[16];
    } unknown_20;

    u128 unknown_30;
    u128 unknown_40;
    s32 unknown_50;

    struct {
        f32 values[3];
    } unknown_54;

    s16 unknown_60;
    s16 unknown_62;
    s16 unknown_64;
    s16 unknown_66;

    struct {
        s8 values[20];
    } buttons;

    s16 unknown_7C;
    s16 unknown_7E;
    s16 unknown_80;
    s16 unknown_82;
    s8 unknown_84;
    s8 unknown_85;
    u8 unknown_86;
    u8 unknown_87;
    u8 unknown_88;
    s8 unknown_89;
    s8 unknown_8A;
    s8 unknown_8B;
    s8 unknown_8C;

    struct {
        u8 values[3];
    } unknown_8D;

    s64 unknown_90;
    s32 unknown_98;
    s32 unknown_9C;
    s8 unknown_A0;

    struct {
        u8 values[3];
    } unknown_A1;

    u16 unknown_A4;
    s8 unknown_A6;
    s8 unknown_A7;
    s8 unknown_A8;
    s8 unknown_A9;

    struct {
        s16 values[0x336];
    } unknown_AA;

    struct {
        s32 values[38 * 3];
    } slots;

    struct {
        s16 values[0x216];
    } unknown_8E0;

    struct {
        s8 values[12];
    } unknown_D0C;

    struct {
        s32 values[32];
    } unknown_D18;

    struct {
        u8 values[8];
    } unknown_D98;

    struct {
        u128 values[0xC6B];
    } full_slots;

    s64 unknown_D450;
    s32 unknown_D458;
    s8 unknown_D45C;

    struct {
        s8 values[0x260];
    } unknown_D45D;
} Save;

extern s32 g_card_status, g_card_result, g_card_transferred;
extern Save *g_card_buffer;
extern Save *D_00428450;
extern s32 D_004283D8[2];
extern s32 D_004283EC;
extern Save D_00543C90[2];
extern u8 D_0046A5B0[];
extern u8 D_0046A630[];
extern void func_0028F570();
extern void release_pool_block(void *);
extern s32 func_001F2300(void *, s32);
extern s32 func_00125608(void *, void *, u32);
extern void func_001F2B90(Save *, void *);

static inline void copy_save(Save *target, const Save *source)
{
    target->signature = source->signature;
    target->unknown_08 = source->unknown_08;
    target->unknown_0C = source->unknown_0C;
    target->unknown_10 = source->unknown_10;
    target->unknown_20 = source->unknown_20;
    target->unknown_30 = source->unknown_30;
    target->unknown_40 = source->unknown_40;
    target->unknown_50 = source->unknown_50;
    target->unknown_54 = source->unknown_54;
    target->unknown_60 = source->unknown_60;
    target->unknown_62 = source->unknown_62;
    target->unknown_64 = source->unknown_64;
    target->unknown_66 = source->unknown_66;
    target->buttons = source->buttons;
    target->unknown_7C = source->unknown_7C;
    target->unknown_7E = source->unknown_7E;
    target->unknown_80 = source->unknown_80;
    target->unknown_82 = source->unknown_82;
    target->unknown_84 = source->unknown_84;
    target->unknown_85 = source->unknown_85;
    target->unknown_86 = source->unknown_86;
    target->unknown_87 = source->unknown_87;
    target->unknown_88 = source->unknown_88;
    target->unknown_89 = source->unknown_89;
    target->unknown_8A = source->unknown_8A;
    target->unknown_8B = source->unknown_8B;
    target->unknown_8C = source->unknown_8C;
    target->unknown_8D = source->unknown_8D;
    target->unknown_90 = source->unknown_90;
    target->unknown_98 = source->unknown_98;
    target->unknown_9C = source->unknown_9C;
    target->unknown_A0 = source->unknown_A0;
    target->unknown_A1 = source->unknown_A1;
    target->unknown_A4 = source->unknown_A4;
    target->unknown_A6 = source->unknown_A6;
    target->unknown_A7 = source->unknown_A7;
    target->unknown_A8 = source->unknown_A8;
    target->unknown_A9 = source->unknown_A9;
    target->unknown_AA = source->unknown_AA;
    target->slots = source->slots;
    target->unknown_8E0 = source->unknown_8E0;
    target->unknown_D0C = source->unknown_D0C;
    target->unknown_D18 = source->unknown_D18;
    target->full_slots = source->full_slots;
    target->unknown_D450 = source->unknown_D450;
    target->unknown_D458 = source->unknown_D458;
    target->unknown_D45C = source->unknown_D45C;
    target->unknown_D45D = source->unknown_D45D;
}

void func_0028EB50(void *task)
{
    switch (g_card_status) {
    case 2:
        if (D_004283D8[D_004283EC] & 0x8000) {
            release_pool_block(g_card_buffer);
            g_card_buffer = NULL;
        } else if (g_card_transferred == sizeof(Save)) {
            D_00428450 = g_card_buffer;
            g_card_buffer = NULL;
            if (func_001F2300(D_00428450, sizeof(Save)) != 0) {
                release_pool_block(D_00428450);
                D_00428450 = NULL;
                D_004283D8[D_004283EC] = 5;
            } else {
                if (func_00125608(D_0046A630, &D_00428450->unknown_30, 0x24) == 0)
                    func_001F2B90(D_00428450, D_0046A5B0);
                copy_save(&D_00543C90[D_004283EC], D_00428450);
                D_00428450 = NULL;
                D_004283D8[D_004283EC] = 4;
            }
        } else {
            D_004283D8[D_004283EC] = 5;
        }
        break;
    case 3:
        if (!(D_004283D8[D_004283EC] & 0x8000)) {
            if (g_card_result <= -11)
                D_004283D8[D_004283EC] = 1;
            else
                D_004283D8[D_004283EC] = 5;
        }
        break;
    default:
        return;
    }
    D_004283EC ^= 1;
    set_task_callback(task, func_0028F570);
}
