#include "m2c_prelude.h"

typedef struct { s8 group, page, choice[8]; } SavedBank;
typedef struct {
    s16 item0, item1, item2;
    SavedBank bank[2];
    u8 reserved1A[2];
    s16 item1C, item1E, item20;
    u8 reserved22[2];
    s32 item24, item28;
    s16 item2C;
    u8 reserved2E[2];
    s32 item30;
    f32 item34, item38;
} SavedOptions;
typedef struct {
    u8 prefix[0x44A];
    s16 item0, item2, item1;
    s32 group[2];
    s32 choice[2][8];
    s32 page[2];
    s16 item2C, item1E, item20, item24, item28;
    u8 reserved4AA[2];
    s32 item1C, item30;
    f32 item34, item38;
} WorkingOptions;

extern SavedOptions D_00496098;
extern WorkingOptions *g_mode_reset_word_00428500;

extern s8 D_0042850C, D_00428510;
void func_002E7A60(void)
{
    SavedOptions *saved = &D_00496098;
    WorkingOptions *active = g_mode_reset_word_00428500;
    s32 count = 0;
    u8 *bank = (u8 *)saved;
    u8 *markers = (u8 *)active;
    u8 *choices = (u8 *)active;
    active->item0 = ((SavedOptions *)bank)->item0;
    active->item2 = ((SavedOptions *)bank)->item2;
    active->item1 = ((SavedOptions *)bank)->item1;
    do {
        *((s32 *)(markers + 0x450)) = *((s8 *)(bank + 6));
        *((s32 *)(markers + 0x498)) = *((s8 *)(bank + 7));
        *((s32 *)(choices + 0x458)) = *((s8 *)(bank + 8));
        *((s32 *)(choices + 0x45C)) = *((s8 *)(bank + 9));
        *((s32 *)(choices + 0x460)) = *((s8 *)(bank + 10));
        *((s32 *)(choices + 0x464)) = *((s8 *)(bank + 11));
        *((s32 *)(choices + 0x468)) = *((s8 *)(bank + 12));
        *((s32 *)(choices + 0x46C)) = *((s8 *)(bank + 13));
        *((s32 *)(choices + 0x470)) = *((s8 *)(bank + 14));
        *((s32 *)(choices + 0x474)) = *((s8 *)(bank + 15));
        ++count;
        bank += sizeof(SavedBank);
        markers += 4;
        choices += 0x20;
    } while (count < 2);
    active->item2C = saved->item2C;
    active->item1E = saved->item1E;
    active->item20 = saved->item20;
    active->item24 = saved->item24;
    active->item28 = saved->item28;
    active->item1C = saved->item1C;
    active->item30 = saved->item30;
    active->item34 = saved->item34;
    active->item38 = saved->item38;
    D_00428510 = (D_0042850C = *(((s8 *)saved) + 0x41));
}
