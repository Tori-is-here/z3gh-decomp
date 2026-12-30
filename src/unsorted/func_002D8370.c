#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
tcb_record *register_tcb(void (*frame)(tcb_record *), void (*retire)(tcb_record *), u32 priority, u32 match_mask, u32 match_value, const char *name);
extern void func_002D8010(tcb_record *);
extern char D_004269F0[];

void func_002D8370(s32 arg0)
{
  *((s32 *) (((s8 *) register_tcb(&func_002D8010, 0, 0, 0, 0, D_004269F0)) + 0x30)) = arg0;
}
