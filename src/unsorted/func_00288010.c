#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
extern tcb_record *register_tcb(void (*frame)(tcb_record *), void (*retire)(tcb_record *), u32, u32, u32, const char *);
extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset_00125858(void *, s32, u32);
extern void func_002BC950(s32, s32, s32, s32, s32);
extern void func_00287C40(tcb_record *);
extern const char D_00422D20[];
extern const char D_00422D30[];

tcb_record *func_00288010(u8 *parent, u8 arg1, u8 arg2)
{
    enum { WORK_INDEX_0 = 0, WORK_INDEX_1 = 1 };
    u8 *work;
    tcb_record *task;

    task = register_tcb(&func_00287C40, 0, 0x2B00, 8, 2, D_00422D20);
    *(u8 **)((u8 *)task + 0x30) = (work = allocate_pool_block(0x5C, 0, D_00422D30, 0x95));
    memset_00125858(work, 0, 0x5C);
    *work = arg1;
    work[1] = arg2;
    *(s8 *)(work + 2) = 0;
    *(s8 *)(work + 3) = -1;
    *(s8 *)(work + 4) = (parent[6] & 1) ? WORK_INDEX_1 : WORK_INDEX_0;
    work[5] = (parent[6] & 2) != 0;
    work[5] = work[5] | ((u8)((parent[6] & 4) ? 2 : 0));
    work[6] = parent[0xD];
    *(s8 *)(work + 7) = -1;
    *(u8 **)(work + 0x10) = parent;
    work[8] = 0;
    func_002BC950(0x4000, (s32)(*(u32 *)(parent + 0x78) + 0x446u), *(s8 *)(work + 4), 0x11404000, 0);
    return task;
}
