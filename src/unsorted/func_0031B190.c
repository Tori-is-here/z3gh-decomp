#include "m2c_prelude.h"
typedef struct tcb_record tcb_record;


typedef void (*Frame)(tcb_record *);
tcb_record *register_tcb(Frame, Frame, u32, u32, u32, const char *);
M2C_UNK set_global_flag_001F35C0();
extern void func_0031AF70(tcb_record *);
extern const char D_00427710[];

void func_0031B190(void)
{
  *((s16 *) (((s8 *) register_tcb(&func_0031AF70, 0, 0x3000, 8, 2, D_00427710)) + 0x34)) = 0;
  set_global_flag_001F35C0();
}
