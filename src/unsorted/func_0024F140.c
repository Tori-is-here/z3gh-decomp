#include "m2c_prelude.h"

extern void set_character_render_scalar_disabled(void *);
extern void set_record_word_0x38_to_minus_one(void *);
extern void retire_tcb_record(void *);
void func_0024F140(u8 *effect)
{
    set_character_render_scalar_disabled(*(void **)(effect + 8));
    if (*(void **)(effect + 0x48) != 0) {
        set_record_word_0x38_to_minus_one(*(void **)(effect + 0x48));
        *(void **)(effect + 0x48) = 0;
    }
    if (*(void **)(effect + 0x4C) != 0) {
        set_record_word_0x38_to_minus_one(*(void **)(effect + 0x4C));
        *(void **)(effect + 0x4C) = 0;
    }
    if (*(void **)(effect + 0x40) != 0) {
        retire_tcb_record(*(void **)(effect + 0x40));
        *(void **)(effect + 0x40) = 0;
    }
}
