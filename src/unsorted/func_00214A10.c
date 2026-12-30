#include <stdint.h>

extern void func_0020FD40(int32_t slot_index);

typedef struct {
    unsigned char prefix[0x20];
    int32_t slot_index;
} TransformTask;

void func_00214A10(const TransformTask *task)
{
    func_0020FD40(task->slot_index);
}
