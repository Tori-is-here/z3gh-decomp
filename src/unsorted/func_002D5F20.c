#include "m2c_prelude.h"

typedef struct Node Node;
typedef struct {
    s32 pad[12];
    Node *nodes;
    s32 pad34;
    s32 count;
} Root;

typedef struct {
    u8 reserved[0x34];
    Root *processing_root;
} DescriptorCallbackContext;

extern void func_0020B650(Root *root);

void func_002D5F20(DescriptorCallbackContext *context)
{
    func_0020B650(context->processing_root);
}
