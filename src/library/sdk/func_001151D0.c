#include "common.h"

typedef struct Alarm {
    struct Alarm *next;
    s32 unknown_04;
    volatile s32 id;
    u32 flags;
    u64 start;
    u64 elapsed;
    u64 length;
    u64 (*handler)(s32, u64, u64, void *, void *);
    void *gp;
    void *argument;
} Alarm;

typedef struct Pool {
    volatile u64 time;
    s32 unknown_08;
    s32 unknown_0C;
    volatile s32 used;
    Alarm *free;
    Alarm *first;
    volatile s32 current;
} Pool;

extern Pool D_003A46C8;

#define T0_COUNT (*(volatile u32 *)0x10001000)
#define T0_MODE (*(volatile u32 *)0x10001010)

void func_00114C10(u32);
void func_00114F80(u64);
void func_00115110(Alarm *);
Alarm *func_00115198(Alarm *);

static __inline__ u64 get_time(void)
{
    u32 count = T0_COUNT;
    u32 mode = T0_MODE;

    if (mode & 0x800) {
        D_003A46C8.time++;
        func_00114C10(mode & ~0x400);
        count = T0_COUNT;
    }
    return ((D_003A46C8.time << 16) | count) << ((mode & 3) * 4);
}

s32 func_001151D0(s32 arg0, s32 arg1, void *arg2)
{
    Alarm *alarm;
    Alarm *next;
    u64 result;
    if ((T0_MODE & 0x400) && (alarm = D_003A46C8.first) != 0) {
        do {
            u64 now;
            u64 limit;
            limit = alarm->length + alarm->start - alarm->elapsed;
            now = get_time();
            if (now < limit)
                break;
            next = func_00115198(alarm);
            now += alarm->elapsed;
            now -= alarm->start;
            D_003A46C8.current = ((s32)alarm << 4) | alarm->id;
            __asm__ volatile("lw $28, %0" : : "m"(alarm->gp));
            result = alarm->handler(((s32)alarm << 4) | alarm->id, alarm->length, now, alarm->argument, arg2);
            if (result == 0) {
                alarm->flags &= ~2;
            } else if (result == -1) {
                alarm->id = 0;
                alarm->flags = 0;
                alarm->next = D_003A46C8.free;
                D_003A46C8.free = alarm;
                D_003A46C8.used--;
            } else {
                if (result < 14745)
                    result = 14745;
                alarm->length += result;
                func_00115110(alarm);
            }
            alarm = next;
        } while (alarm != 0);
    }
    D_003A46C8.current = -1;
    func_00114F80(get_time());
    get_time();
    __asm__ volatile("sync\n\tei");
    return 0;
}
