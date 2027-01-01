#include "common.h"

typedef struct Ring {
    u8 *first;
    s32 first_size;
    u8 *second;
    s32 second_size;
} Ring;

s32 func_0017F170(const u8 *);
u8 *func_0017F208(u8 *, s32, s32);
void *memcpy(void *, const void *, u32);

static inline u8 *tell(u8 *p, s32 *out)
{
    if (p != 0)
        *out = func_0017F170(p);
    return p;
}

static inline u8 *tell2(u8 *p, s32 *out)
{
    if (p == 0)
        return p;
    *out = func_0017F170(p);
    return p;
}

static inline u8 *tailf(u8 *p, s32 n, s32 mask, s32 *out)
{
    u8 *r = func_0017F208(p + n, n, mask);
    if (r != 0)
        *out = func_0017F170(r);
    return r;
}

static inline u8 *tail2(u8 *p, s32 n, s32 mask, s32 *out)
{
    u8 *r = func_0017F208(p + n, n, mask);
    if (r == 0)
        return r;
    *out = func_0017F170(r);
    return r;
}

u8 *func_00195108(Ring *arg0, s32 arg1, s32 *arg2)
{
    u8 *found;
    u8 buffer[16];
    s32 i;
    s32 head;
    s32 tail;
    s32 count;
    s32 code;
    do {
    } while (0);
    *arg2 = 0;
    if (arg0->second_size != 0) {
        found = func_0017F208(arg0->second + arg0->second_size, arg0->second_size, arg1);
        if (found != 0) {
            *arg2 = func_0017F170(found);
            return found;
        }
        head = arg0->first_size;
        if (head >= 4)
            head = 3;
        tail = arg0->second_size;
        if (tail >= 4)
            tail = 3;
        memcpy(buffer, arg0->first + arg0->first_size - head, head);
        memcpy(buffer + head, arg0->second, tail);
        count = head + tail - 3;
        for (i = 0; i < count; i++) {
            code = func_0017F170(buffer + i);
            if (code & arg1) {
                found = arg0->first + arg0->first_size - head + i;
                *arg2 = code;
                return found;
            }
        }
    }
    found = func_0017F208(arg0->first + arg0->first_size, arg0->first_size, arg1);
    if (found == 0)
        do {
            return found;
        } while (0);
    *arg2 = func_0017F170(found);
    return found;
}
