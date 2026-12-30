#include <stdint.h>

extern void func_00320990(int32_t controller_index);

typedef struct {
    unsigned char prefix[0x30];
    int32_t controller_index;
} VibrationTask;

void func_001D7F60(const VibrationTask *task)
{
    func_00320990(task->controller_index);
}
