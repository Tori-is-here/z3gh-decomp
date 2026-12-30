#include "m2c_prelude.h"
M2C_UNK update_character_state_record_for_selection();
extern u8 *D_00428160;
extern s8 D_0046A5CC[];
void dispatch_character_state_record_operation(void)
{
    u8 *p = D_00428160;
    u8 *s = p + 0x830;
    s32 index;
    switch (*((s16 *)(p + 0x7E2))) {
    case 0:
        if (*((s8 *)(s + 0x2015)))
            s = *((u8 **)(s + 0x1358));
        update_character_state_record_for_selection(s, p);
        (*((u8 **)(s + 0x1354)))[0xCBD] = 1;
        (*((u8 **)(s + 0x1354)))[0x1FF8] = 0;
        break;

    case 1:
        index = *((s32 *)(p + 0x8940));
        if (index < 0) {
            update_character_state_record_for_selection(*((u8 **)(p + 0x891C)), p);
            update_character_state_record_for_selection(*((u8 **)(D_00428160 + 0x8920)));
        } else {
            s += index * 0x2030;
            update_character_state_record_for_selection(s, p);
            (*((u8 **)(s + 0x1354)))[0xCBD] = 1;
            (*((u8 **)(s + 0x1354)))[0x1FF8] = 0;
        }
        break;

    case 2:

    case 5:
        index = *((s32 *)(p + 0x8940));
        if (index < 0) {
            update_character_state_record_for_selection(*((u8 **)(p + 0x891C)), p);
            update_character_state_record_for_selection(*((u8 **)(D_00428160 + 0x8920)));
        } else if (*((s32 *)(p + 0x8944)) >= 0 || *((s16 *)(p + 0x7E2)) == 5 && *D_0046A5CC == 3) {
            s += index * 0x2030;
            update_character_state_record_for_selection(s, p);
            (*((u8 **)(s + 0x1354)))[0xCBD] = 1;
            (*((u8 **)(s + 0x1354)))[0x1FF8] = 0;
        } else {
            s32 offset = index * 0x2030;
            offset += (s32)s;
            s = *((u8 **)(offset + 0x1354));
            update_character_state_record_for_selection(s, p);
            (*((u8 **)(s + 0x1354)))[0xCBD] = 1;
            (*((u8 **)(s + 0x1354)))[0x1FF8] = 0;
        }
        break;
    }
}
