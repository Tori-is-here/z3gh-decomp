#include "m2c_prelude.h"
extern s32 D_0042800C, D_00428018;
extern u8 *D_00428010, *D_00428014;
extern u8 D_004364C0[];
extern void *find_context_resource_record(void *, u32);
void func_00146FC0(u32 selector, u32 index, u32 flags)
{
    u8 *context;
    const u32 *entry;
    u8 *header;
    u32 key;
    u8 *record;
    selector &= (u32)D_0042800C;
    context = D_004364C0 + (selector << 6);
    index -= *(const u32 *)(D_00428010 + 0x18);
    entry = (const u32 *)(D_00428014 + (index << 2));
    header = *(u8 *volatile *)&D_00428010;
    key = *(const volatile u32 *)(header + *entry);
    record = find_context_resource_record(context, key + (u32)*(volatile s32 *)&D_00428018);
    if (record != 0) {
        u32 set = flags & 0x3000u;
        *(u32 *)(record + 0x1c) |= set;
    }
}
