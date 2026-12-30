#include "m2c_prelude.h"

typedef struct Node { u8 pad[0x20]; u32 flags; struct Node *next, *previous; } Node;
extern Node D_004D2630, D_004D26E0;
extern Node *D_004D2230[0x100];
extern s32 D_0042821C;
void func_001F9C00(void)
{
    Node *node;
    s32 i;
    for (node = &D_004D2630; node != &D_004D26E0; node = node->next) {
        if ((node->flags & 0x2800) == 0x2800) {
            for (i = 0; i < 0x100; i++) {
                if (D_004D2230[i] == node) {
                    node->previous->next = node->next;
                    node->next->previous = node->previous;
                    D_004D2230[i] = 0;
                    D_0042821C--;
                    break;
                }
            }
        }
    }
}
