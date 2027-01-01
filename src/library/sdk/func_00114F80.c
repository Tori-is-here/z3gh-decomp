#include "common.h"

typedef struct Alarm {
    struct Alarm *next;
    s32 pad_04[3];
    u64 start;
    u64 elapsed;
    u64 length;
} Alarm;

typedef struct Queue {
    u8 pad_00[0x18];
    Alarm *first;
    s32 busy;
} Queue;

extern Queue D_003A46C8;

void func_00114C10(s32);
void func_00114C20(s32);

void func_00114F80(s64 arg0)
{
    Alarm *alarm = D_003A46C8.first;

    if (D_003A46C8.busy >= 0)
        return;
    {
        u32 mode = *(volatile u32 *)0x10001010;
        u64 time;
        s32 shift;
        if (alarm == NULL) {
            func_00114C20(0);
            func_00114C10(mode & ~0x800);
            return;
        }
        time = alarm->length + alarm->start - alarm->elapsed;
        for (alarm = alarm->next; alarm != NULL; alarm = alarm->next) {
            u64 next = alarm->length + alarm->start - alarm->elapsed;
            if (next < time + 0x7333)
                time = next;
            else
                break;
        }
        if ((s64)(time - arg0) < 0x7333) {
            func_00114C20(*(volatile u32 *)0x10001000 + (s32)((u64)0x7333 >> ((mode & 3) * 4)));
            func_00114C10(mode & ~0x800);
            return;
        }
        {
            func_00114C10(mode & ~0x800);
            func_00114C20((s32)(time >> ((mode & 3) * 4)));
        }
    }
}
