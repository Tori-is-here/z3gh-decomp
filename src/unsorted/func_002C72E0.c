#include "m2c_prelude.h"

typedef struct State { u8 unknown_000[0x160]; void *records[8]; s32 numbers[8]; u8 unknown_1A0[0x10]; void *task; } State;
extern State *D_00427D24;
extern void retire_tcb_record(void *);
extern void set_record_word_0x38_to_minus_one(void *);
void func_002C72E0(void)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        if (D_00427D24->records[i] != 0) {
            set_record_word_0x38_to_minus_one(D_00427D24->records[i]);
            D_00427D24->records[i] = 0;
        }
        D_00427D24->numbers[i] = -1;
    }
    if (D_00427D24->task != 0) {
        retire_tcb_record(D_00427D24->task);
        D_00427D24->task = 0;
    }
}
