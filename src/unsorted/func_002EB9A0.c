#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
extern tcb_record *register_tcb(void (*frame_callback)(tcb_record *),
    void (*retire_callback)(tcb_record *), u32 priority, u32 match_mask,
    u32 match_value, const char *name);
extern void set_global_flag_001F35C0(void);
extern void *g_mode_reset_word_00428518;
extern const char D_00426CC8[];
extern void func_002EB7C0(tcb_record *task);

void func_002EB9A0(void)
{
    set_global_flag_001F35C0();
    register_tcb(func_002EB7C0, 0, 0x8000, 2, 0x10000, D_00426CC8);
    M2C_FIELD(g_mode_reset_word_00428518, s32 *, 4) = 1;
}
