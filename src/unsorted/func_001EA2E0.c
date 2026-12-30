#include "m2c_prelude.h"
M2C_UNK func_00144B50();
M2C_UNK func_00144CA0();
M2C_UNK func_00144E30();
M2C_UNK release_file_work_reference();
M2C_UNK retire_tcb_record();
extern s32 D_00427FA8;
extern s32 D_00428160;
extern s32 D_004281C4;
void func_001EA2E0(u8 *arg0)
{
    s32 i;
    u8 *entry = (u8 *)(D_00428160 + 0x290);
    s32 *state = (s32 *)(arg0 + 0x30);
    s32 count;
    u8 *selected;
    if (D_00427FA8 != 0)
        return;
    count = state[2];
    if (state[1] >= count) {
        for (i = 0; i < count; i++) {
            if (((void *)(*((s32 *)(entry + 0x30)))) != 0) {
                release_file_work_reference(*((s32 *)(entry + 0x30)));
                *((s32 *)(entry + 0x30)) = 0;
            }
            func_00144E30(*((s32 *)(entry + 0x20)) + 9, *((s32 *)entry));
            entry += 0xCC;
            count = state[2];
        }

        retire_tcb_record(arg0);
        D_004281C4 = 0;
        return;
    }
    switch (state[0]) {
    case 0:
        selected = (u8 *)(state[1] * 0xCC);
        selected += (s32)entry;
        if (*((s32 *)(selected + 0x30)) == 0) {
            state[1] = state[1] + 1;
            break;
        }
        state[0] = 1;

    case 1:
        func_00144CA0(entry + state[1] * 0xCC);
        state[0] = 2;
        break;

    case 2:
        func_00144B50(entry + state[1] * 0xCC + 0x20);
        state[0] = 0;
        state[1]++;
        break;
    }
}
