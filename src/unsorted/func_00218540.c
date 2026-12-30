#include "m2c_prelude.h"

typedef struct Work {
    u8 unknown_000[0x188];
    void *tasks[2];
    s32 values[2];
    u8 unknown_198[8];
    void *records[2];
} Work;
extern Work *D_004279D4;
extern void retire_tcb_record(void *);
extern void set_record_word_0x38_to_minus_one(void *);
/* Closes one player's effect, or both for -1. */
void func_00218540(u32 player)
{
    s32 i;

    if (player != -1) {
        void *record;
        void *task = D_004279D4->tasks[player];

        if (task != 0) {
            retire_tcb_record(task);
            D_004279D4->tasks[player] = 0;
        }
        record = D_004279D4->records[player];
        if (record != 0) {
            set_record_word_0x38_to_minus_one(record);
            D_004279D4->records[player] = 0;
        }
        D_004279D4->values[player] = 0;
    } else {
        for (i = 0; i < 2; i++) {
            if (D_004279D4->tasks[i] != 0) {
                retire_tcb_record(D_004279D4->tasks[i]);
                D_004279D4->tasks[i] = 0;
            }
            if (D_004279D4->records[i] != 0) {
                set_record_word_0x38_to_minus_one(D_004279D4->records[i]);
                D_004279D4->records[i] = 0;
            }
            D_004279D4->values[i] = 0;
        }
    }
}
