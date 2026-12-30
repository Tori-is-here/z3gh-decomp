#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*StageMenuTick)(tcb_record *);
void func_0028C410();
void func_002BD930(void);
s32 advance_pseudorandom_state(s32);
u8 *allocate_pool_block();
void *memset_00125858();
u8 *register_tcb();
extern u8 D_00422E78[], D_00422E88[], D_00422E98[];
extern u8 *D_004283CC;
extern u16 D_0046A5C0[];
extern void func_0028C650();
extern void func_0028D170(tcb_record *);

u8 *func_0028D530(u8 arg0, u8 arg1)
{
    u8 *obj;
    u8 *parent = D_004283CC;
    u8 *task;
    u8 *child;
    u32 saved = *D_0046A5C0;
    unsigned short new_var;
    if ((arg1 & 0xff) > 12) {
        arg1 = 0;
    }
    task = (*((u8 **)(parent + 0x14)) = register_tcb(func_0028D170, 0, 0x26A0, 8, 2, D_00422E78));
    obj = (*((u8 **)(task + 0x30)) = allocate_pool_block(0x290, 0, D_00422E88, 0x127));
    memset_00125858(obj, 0, 0x290);
    *((s16 *)(obj + 0x23c)) = arg0 & 0xff;
    *((s16 *)(obj + 0x25e)) = -1;
    *((s16 *)(obj + 0x25c)) = arg1 & 0xff;
    *((s32 *)(obj + 0x270)) = 0;
    *((s32 *)(obj + 0x274)) = 0;
    *(obj + 0x262) = 1;
    *(obj + 0x264) = 1;
    *((s8 *)(obj + 0x267)) = -1;
    *((f32 *)(obj + 0x280)) = 60.0f * ((u32)(advance_pseudorandom_state(0x20) + 1 & 7));
    *(obj + 0x266) = 1;
    *((s32 *)(obj + 0x284)) = 0;
    *((u8 **)(obj + 0x230)) = register_tcb(func_0028C650, 0, 0x2680, 8, 2, D_00422E98);
    child = *((u8 **)(obj + 0x230));
    *((s32 *)(child + 0x30)) = -1;
    *((s16 *)(child + 0x34)) = -1;
    new_var = saved & 0xffff | 0x1000;
    *((s16 *)(child + 0x36)) = -1;
    func_0028C410(obj, new_var);
    func_002BD930();
    return task;
}
