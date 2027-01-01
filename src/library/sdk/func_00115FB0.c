#include "common.h"

typedef struct Node {
    struct Node *next;
    volatile s32 id;
    s32 function;
    s32 data;
} Node;

s32 disable_interrupts(void);
s32 enable_interrupts(void);
s32 func_001155B8(void);
void func_00115850(s32);
void func_00115CD8(s32, s32, void *, Node *);

extern Node *D_00430380;

void func_00115F50(void);

static __inline__ Node *take(void)
{
    Node *node = D_00430380;

    if (node)
        D_00430380 = node->next;
    return node;
}

s32 func_00115FB0(u32 arg0, s32 arg1, s32 arg2)
{
    Node *node;
    s32 id;
    s32 enabled;
    if (!arg1)
        return 0x80000016;
    enabled = disable_interrupts();
    node = take();
    if (!node) {
        if (enabled)
            enable_interrupts();
        return 0x80008005;
    }
    id = func_001155B8();
    if (id < 0) {
        node->next = D_00430380;
        node->id = 0;
        D_00430380 = node;
        if (enabled)
            enable_interrupts();
        return id;
    }
    node->id = id;
    node->function = arg1;
    node->data = arg2;
    func_00115CD8(id, arg0, func_00115F50, node);
    func_00115850(id);
    if (enabled)
        enable_interrupts();
    return (((s32)node << 4) | (id & 0xFE)) | 1;
}
