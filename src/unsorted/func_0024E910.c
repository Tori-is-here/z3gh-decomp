#include "m2c_prelude.h"

extern void set_record_word_0x38_to_minus_one(void *);
extern void retire_tcb_record(void *);
void func_0024E910(u8 *effect)
{
    if (*(void **)(effect + 0x44) != 0) {
        set_record_word_0x38_to_minus_one(*(void **)(effect + 0x44));
        *(void **)(effect + 0x44) = 0;
    }
    if (*(void **)(effect + 0x40) != 0) {
        retire_tcb_record(*(void **)(effect + 0x40));
        *(void **)(effect + 0x40) = 0;
    }
}
